"""Independently check every printed count and a fixed seed range."""
import ctypes
import os
import tempfile
import re
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[1]
text = (root / 'program_output.txt').read_text()
seed = int(re.search(r'Seed: (\d+)', text)[1])
libc = ctypes.CDLL(None)
libc.srand(seed)

def word():
    return (libc.rand() % 256) * 256 + libc.rand() % 256

key = (word() << 16) | word()
assert key == int(re.search(r'Master key: ([0-9A-F]+)', text)[1], 16)
keys = [(key >> shift) & 65535 for shift in (16, 12, 8, 4, 0)]
s = [14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7]
inv = [s.index(i) for i in range(16)]
p = [1,5,9,13,2,6,10,14,3,7,11,15,4,8,12,16]

def encrypt(x):
    for r in range(4):
        x ^= keys[r]
        x = sum(s[(x >> shift) & 15] << shift for shift in (0,4,8,12))
        if r < 3:
            bits = f'{x:016b}'
            out = ['0'] * 16
            for i, dest in enumerate(p):
                out[dest-1] = bits[i]
            x = int(''.join(out), 2)
    return x ^ keys[4]

pairs = [(x, encrypt(x)) for x in [word() for _ in range(8000)]]
shown = re.findall(r'^  ([0-9A-F]{4}) -> ([0-9A-F]{4})$', text, re.M)
assert [(int(a,16), int(b,16)) for a,b in shown] == pairs[:5]
# Aggregate by the three relevant quantities before evaluating guesses.
hist = {}
for x,y in pairs:
    parity = int(f'{x:016b}'[4]) ^ int(f'{x:016b}'[6]) ^ int(f'{x:016b}'[7])
    item = (parity, (y >> 8) & 15, y & 15)
    hist[item] = hist.get(item, 0) + 1
rows = re.findall(r'^ ([0-9A-F]{2})    ([01]{8})\s+(\d+)\s+(\d+)$', text, re.M)
assert len(rows) == 256
for index, (g,bits,count,score) in enumerate(rows):
    guess = int(g,16)
    assert guess == index and int(bits,2) == guess
    total = 0
    for (parity,a,b), frequency in hist.items():
        u,v = inv[a ^ (guess >> 4)], inv[b ^ (guess & 15)]
        z = parity ^ ((u >> 2) & 1) ^ (u & 1) ^ ((v >> 2) & 1) ^ (v & 1)
        if z == 0:
            total += frequency
    assert total == int(count)
    assert abs(total-4000) == int(score)
print('PASS: independent Python encryption and all 256 output counts/scores')

# Control the clock only in a temporary test binary. The submission needs no input.
with tempfile.TemporaryDirectory() as directory:
    clock = Path(directory) / 'clock.c'
    binary = Path(directory) / 'lab09'
    clock.write_text("""#include <time.h>
#include <stdlib.h>
time_t time(time_t *p) {
    time_t value = (time_t)strtoul(getenv("LAB09_TEST_SEED"), NULL, 10);
    if (p) *p = value;
    return value;
}
""")
    subprocess.run(['gcc', '-std=c11', '-O2', str(root/'spn.c'),
                    str(clock), '-o', str(binary)], check=True)
    matches = 0
    failures = []
    for seed in range(1,31):
        env = dict(os.environ, LAB09_TEST_SEED=str(seed))
        output = subprocess.check_output([str(binary)], env=env, text=True)
        assert len(re.findall(r'^ [0-9A-F]{2}    [01]{8}', output, re.M)) == 256
        if 'Result: MATCH\n' in output:
            matches += 1
        else:
            failures.append(seed)
    print(f'Statistical trial: {matches}/30 matches for seeds 1..30')
    print(f'Nonmatching seeds: {failures}')
