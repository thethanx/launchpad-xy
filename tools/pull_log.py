#!/usr/bin/env python3
"""List the OP-XY logs, pull the newest one, and check the bend_probe dump.

    python3 tools/pull_log.py                # the newest log on the device
    python3 tools/pull_log.py --name log_2026-12-09_13.14.38_0.txt
    python3 tools/pull_log.py --probe        # the probe's own file, not a log
    python3 tools/pull_log.py --file <copy>  # check a copy, no device

The probe writes the dump to `user/bend_probe.txt` now, because the device's
log file closes about 5.3 s after boot and a line written later never reaches
the disk. `--probe` pulls that file; `--name` and `--file` still read a log.

The device must be in file-transfer mode (MTP). This lists `logs/`, picks the
newest log by its name (the name holds the boot's date and time), and copies it
to `--out` (default `~/opxy-logs`, outside every checkout, as the rules here
require). A copy that already exists gets a number, so the pull never fails on
an existing file.

Then it checks the `bend_probe` dump in the copy:

- the base line, `base 86bd027c 1000`;
- the done line, `done <n>`, where `n` is hex like the offsets;
- the number of word lines equals `n`;
- the base line is the first `bend_probe` line, so the start of the dump was
  not dropped when the log's fixed-size buffer wrapped.

The last check decides whether the log kept the whole dump. The exit status is
1 if any check fails.
"""
import argparse
import subprocess
import sys
from pathlib import Path

TAG = 'bend_probe'
WORDS = '1000'  # the probe's window: 4096 words from the loaded project's own address


def sdk_folder() -> Path:
    """The open-xy checkout beside this one."""
    sdk = Path(__file__).resolve().parents[2] / 'open-xy'
    if not (sdk / 'sdk.py').is_file():
        sys.exit(f'FAIL: no open-xy checkout beside open-xy-personal ({sdk})')
    return sdk


def python_for(sdk: Path) -> str:
    for candidate in (sdk / '.venv/bin/python', sdk / '.venv/Scripts/python.exe'):
        if candidate.is_file():
            return str(candidate)
    return sys.executable


def device(sdk: Path, *arguments: str) -> str:
    """Run `sdk.py device ...` and give its output; stop on a refusal."""
    command = [python_for(sdk), str(sdk / 'sdk.py'), 'device', *arguments]
    done = subprocess.run(command, cwd=sdk, capture_output=True, text=True)
    output = (done.stdout + done.stderr).strip()
    if done.returncode or 'FAIL' in output:
        sys.exit(output or f'FAIL: device {arguments[0]} failed')
    return output


def payload(line: str):
    """The text after the tag, from the log or the probe's own file.

    ` 1.2: I bend_probe[1]: base ...` and `bend_probe base ...` both give `base ...`.
    """
    at = line.find(TAG)
    if at < 0:
        return None
    rest = line[at + len(TAG):]
    end = rest.find(']: ')
    if end >= 0:
        rest = rest[end + 3:]
    return rest.strip(' \t\r')


def check(text: str) -> list[str]:
    """One line for each check, each starting with PASS or FAIL, and a last verdict."""
    lines = [part for part in (payload(line) for line in text.splitlines()) if part]
    if not lines:
        return ['FAIL no bend_probe lines: the probe did not run, or another OS is installed']
    awake = [part for part in lines if part.startswith('awake')]
    if awake:
        lines = [part for part in lines if not part.startswith('awake')]
        if not lines:
            return ['PASS awake line: the tick runs',
                    'FAIL no dump: no project is loaded, so there is nothing to scan yet']
    base = next((part for part in lines if part.startswith('base ')), None)
    done = next((part for part in lines if part.startswith('done ')), None)
    pointer = next((part for part in lines if part.startswith('pointer ')), None)
    words = [part for part in lines if ':' in part]
    report, ok = [], True

    if base is None:
        report.append('FAIL no base line: the dump has no header')
        ok = False
    else:
        fields = base.split()
        if len(fields) == 3 and fields[0] == 'base' and fields[2] == WORDS and all(
                c in '0123456789abcdef' for c in fields[1].lower()):
            report.append(f'PASS base line: {base}')
        else:
            report.append(f'FAIL base line is "{base}", not "base <address> {WORDS}": another window or build')
            ok = False
    if pointer:
        report.append(f'note project pointer: {pointer.split()[1]}')

    if done is None:
        report.append('FAIL no done line: the dump did not finish, or the log lost its end')
        ok = False
        report.append('FAIL word lines: cannot compare without the done count')
        ok = False
    else:
        report.append(f'PASS done line: {done}')
        try:
            counted = int(done.split()[1], 16)
        except (IndexError, ValueError):
            counted = None
        if counted is None:
            report.append(f'FAIL done line has no hex count: {done}')
            ok = False
        elif len(words) == counted:
            report.append(f'PASS word lines: {len(words)} = 0x{counted:x}')
        else:
            report.append(f'FAIL word lines: {len(words)} in the copy, 0x{counted:x} ({counted}) in the done line')
            ok = False

    if base and lines[0].startswith('base '):
        report.append('PASS head kept: the base line comes first')
    else:
        report.append('FAIL head lost: the base line is not the first bend_probe line '
                      '(the dump lost its start)')
        ok = False

    report.append('whole dump: yes' if ok else 'whole dump: no')
    return report


def main(arguments=None) -> int:
    parser = argparse.ArgumentParser(prog='pull_log.py', description=__doc__.split('\n\n')[0])
    parser.add_argument('--name', help='log file name to pull (default: the newest)')
    parser.add_argument('--out', type=Path, help='folder for the copy, outside every checkout (default ~/opxy-logs)')
    parser.add_argument('--file', type=Path, help='check a copy already pulled; no device')
    parser.add_argument('--probe', action='store_true',
                        help='pull the probe\'s own file (user/bend_probe.txt) instead of a log')
    parser.add_argument('--state', action='store_true',
                        help='pull the bend diagnostic (user/bend_state.txt) and print it')
    args = parser.parse_args(arguments)

    if args.state:
        sdk = sdk_folder()
        folder = args.out or Path.home() / 'opxy-logs'
        folder.mkdir(parents=True, exist_ok=True)
        copy, number = folder / 'bend_state.txt', 1
        while copy.exists():
            number += 1
            copy = folder / f'bend_state.{number}.txt'
        print(device(sdk, 'pull', 'user/bend_state.txt', '--out', str(copy)))
        print(copy.read_text(errors='replace').strip())
        return 0

    if args.probe and not args.file:
        sdk = sdk_folder()
        folder = args.out or Path.home() / 'opxy-logs'
        folder.mkdir(parents=True, exist_ok=True)
        copy, number = folder / 'bend_probe.txt', 1
        while copy.exists():
            number += 1
            copy = folder / f'bend_probe.{number}.txt'
        print(device(sdk, 'pull', 'user/bend_probe.txt', '--out', str(copy)))
        args.file = copy

    if args.file:
        copy = args.file
        if not copy.is_file():
            sys.exit(f'FAIL: no file {copy}')
    else:
        sdk = sdk_folder()
        listing = device(sdk, 'list', 'logs')
        names = sorted(line.split('  ')[0].strip() for line in listing.splitlines()
                       if line.strip() and not line.rstrip().endswith('/'))
        names = [name for name in names if name.lower().endswith('.txt')]
        if not names:
            sys.exit('FAIL: no logs on the device')
        name = args.name or names[-1]
        if name not in names:
            sys.exit(f'FAIL: no log {name} on the device; the newest is {names[-1]}')
        folder = args.out or Path.home() / 'opxy-logs'
        folder.mkdir(parents=True, exist_ok=True)
        copy, number = folder / name, 1
        while copy.exists():
            number += 1
            copy = folder / f'{Path(name).stem}.{number}.txt'
        print(f'newest log: {name}')
        print(device(sdk, 'pull', f'logs/{name}', '--out', str(copy)))

    print(f'copy: {copy}')
    report = check(copy.read_text(errors='replace'))
    print('\n'.join(report))
    return 0 if report[-1] == 'whole dump: yes' else 1


if __name__ == '__main__':
    raise SystemExit(main())
