import sys
from math import gcd


def main():
    data = sys.stdin.buffer
    first = data.readline().split()
    if not first:
        return
    b = int(first[0]); n = int(first[1]); q = int(first[2])
    pairs = []
    maxr = 0
    for _ in range(n):
        line = data.readline().split()
        while len(line) < 2:
            line += data.readline().split()
        e = int(line[0]); r = int(line[1])
        pairs.append((e, r))
        if r > maxr:
            maxr = r
    queries = []
    while len(queries) < q:
        line = data.readline()
        if not line:
            break
        queries.extend(int(x) for x in line.split())
    pairs.append((0, 1))
    pairs.sort(key=lambda x: x[0])

    # collect smallest adjacent gaps
    gaps = []
    for i in range(len(pairs) - 1):
        d = pairs[i + 1][0] - pairs[i][0]
        gaps.append((d, i))
    gaps.sort()
    g = 0
    tried = 0
    for d, i in gaps:
        e1, r1 = pairs[i]
        e2, r2 = pairs[i + 1]
        v = r1 * pow(b, d) - r2
        if v < 0:
            v = -v
        if v == 0:
            continue
        g = gcd(g, v)
        tried += 1
        if tried >= 40:
            break
    # fallback/robustness: if gcd too small or uncertain, take more gaps
    if g <= maxr:
        for d, i in gaps:
            e1, r1 = pairs[i]
            e2, r2 = pairs[i + 1]
            v = r1 * pow(b, d) - r2
            if v < 0:
                v = -v
            if v == 0:
                continue
            g = gcd(g, v)
            if g > maxr:
                break
    m = g
    out = []
    for a in queries[:q]:
        out.append(str(pow(b, a, m)))
    sys.stdout.write('\n'.join(out) + '\n')


if __name__ == '__main__':
    main()
