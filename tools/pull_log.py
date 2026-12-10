#!/usr/bin/env python3
"""List the OP-XY logs, pull the newest one, and print it.

    python3 tools/pull_log.py                   # the newest log on the device
    python3 tools/pull_log.py --name log_2026-12-10_00.14.38_0.txt
    python3 tools/pull_log.py --file ~/opxy-logs/log_2026-12-10_00.14.38_0.txt
    python3 tools/pull_log.py --tail 40         # print only the last 40 lines

The device must be in file-transfer mode (MTP). This lists `logs/`, picks the
newest log by its name (the name holds the boot's date and time), and copies it
to `--out` (default `~/opxy-logs`, outside every checkout, as the rules here
require). A copy that already exists gets a number, so the pull never fails on
an existing file. Nothing here writes to the device.
"""
import argparse
import subprocess
import sys
from pathlib import Path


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


def main(arguments=None) -> int:
    parser = argparse.ArgumentParser(prog='pull_log.py', description=__doc__.split('\n\n')[0])
    parser.add_argument('--name', help='log file name to pull (default: the newest)')
    parser.add_argument('--out', type=Path, help='folder for the copy, outside every checkout (default ~/opxy-logs)')
    parser.add_argument('--file', type=Path, help='print a copy already pulled; no device')
    parser.add_argument('--tail', type=int, help='print only the last N lines')
    args = parser.parse_args(arguments)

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
        print(f'log: {name}')
        print(device(sdk, 'pull', f'logs/{name}', '--out', str(copy)))

    lines = copy.read_text(errors='replace').splitlines()
    print(f'copy: {copy} ({len(lines)} lines)')
    print('\n'.join(lines[-args.tail:] if args.tail else lines))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
