"""Read the stock 1.2.1 image from the personal recipe: bytes, strings, code.

The image is the device's own /upgrade/firmware/blackfin/bin/os.ldr, named by
the recipe's `stock_os`. Nothing here writes to the image, and no firmware
bytes are stored in this repository: only the addresses and the tool.

    python3 tools/stock_image.py words
    python3 tools/stock_image.py dump 0x8406e640 64
    python3 tools/stock_image.py dis 0x8d568ea8 48
    python3 tools/stock_image.py strings bendrange

`words` reads stock's own name table for the live track words 42..57. The
function at 0x8d568ea8 names a word: below 42 it returns an empty string;
from 42 it indexes the pointer table at 0x8406e640. The table address comes
from that function's `P0` load, and the count from its `R1 = 42` bound.
"""
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SDK = ROOT.parent / 'open-xy'
OBJDUMP = SDK / 'local/toolchain/bin/bfin-elf-objdump'
WINDOW = (0x8c000000, 0x8e000000)  # the application's code and data
sys.path.insert(0, str(SDK))
from tooling.formats import ldr  # noqa: E402


def recipe():
    return json.loads((ROOT / 'recipe.json').read_text(encoding='utf-8'))


def image_path():
    return Path(os.path.expanduser(recipe()['firmware']['stock_os'])).read_bytes()


def blocks():
    return ldr(image_path())


def read(addr, size, source=None):
    for block in source if source is not None else blocks():
        if block['fill']:
            continue
        if block['target'] <= addr and addr + size <= block['target'] + block['count']:
            base = image_path()
            start = block['offset'] + 16 + addr - block['target']
            return base[start:start + size]
    raise SystemExit('not a stored payload interval: 0x%08x' % addr)


def window():
    """The app window as one flat file, so objdump can map addresses itself."""
    low, high = WINDOW
    image = bytearray(high - low)
    base = image_path()
    for block in blocks():
        if block['fill']:
            continue
        start, end = max(block['target'], low), min(block['target'] + block['count'], high)
        if start >= end:
            continue
        image[start - low:end - low] = base[block['offset'] + 16 + (start - block['target']):
                                              block['offset'] + 16 + (end - block['target'])]
    path = Path(os.environ.get('TMPDIR', '/tmp')) / 'opxy-window.bin'
    path.write_bytes(image)
    return path, low


def objdump(addr, size):
    path, low = window()
    result = subprocess.run([str(OBJDUMP), '-D', '-b', 'binary', '-m', 'bfin',
                             '--adjust-vma=0x%x' % low,
                             '--start-address=0x%x' % addr,
                             '--stop-address=0x%x' % (addr + size), str(path)],
                            capture_output=True, text=True, check=True)
    return '\n'.join(result.stdout.splitlines()[7:])


def string(addr):
    data = read(addr, 64)
    return data.split(b'\0')[0].decode('latin1')


def main(argv):
    command = argv[1] if len(argv) > 1 else ''
    if command == 'words':
        first = int(argv[2], 0) if len(argv) > 2 else 42
        table = int(argv[3], 0) if len(argv) > 3 else 0x8406e640
        for i in range(16):
            pointer = struct.unpack('<I', read(table + i * 4, 4))[0]
            print('word %2d  %s  %r' % (first + i, hex(pointer), string(pointer)))
    elif command == 'dump':
        addr, size = int(argv[2], 0), int(argv[3], 0)
        data = read(addr, size)
        for i in range(0, len(data), 16):
            chunk = data[i:i + 16]
            print('%08x  %-47s  %s' % (addr + i, chunk.hex(),
                                       ''.join(chr(c) if 32 <= c < 127 else '.' for c in chunk)))
    elif command == 'dis':
        print(objdump(int(argv[2], 0), int(argv[3], 0)))
    elif command == 'strings':
        needle = argv[2].encode()
        for block in blocks():
            if block['fill']:
                continue
            payload = read(block['target'], block['count'], [block])
            i = 0
            while True:
                i = payload.find(needle, i)
                if i < 0:
                    break
                print('0x%08x  %r' % (block['target'] + i, string(block['target'] + i)))
                i += 1
    else:
        raise SystemExit(__doc__)


if __name__ == '__main__':
    main(sys.argv)
