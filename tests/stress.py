"""Exercise both many reads per line and many lines per read."""
from pathlib import Path
import subprocess
import sys

binary, path = sys.argv[1:]
data = b"a" * 200000 + b"\n" + b"x\n" * 30000 + b"tail"
Path(path).write_bytes(data)
expected = b"1|" + b"a" * 200000 + b"\n" + b"1|x\n" * 30000 + b"0|tail\n"
try:
    output = subprocess.check_output([binary, path], timeout=10)
except subprocess.TimeoutExpired:
    sys.exit("timeout reading a long line and 30000 short lines")
if output != expected:
    sys.exit("incorrect output for mixed line lengths")
print("mixed lengths passed")
