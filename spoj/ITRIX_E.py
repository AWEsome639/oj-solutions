import sys
def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    idx = 1
    for _ in range(t):
        m = int(data[idx]); n = int(data[idx+1]); idx += 2
        if m > n:
            m, n = n, m
        mn = m * n
        total = mn * (mn - 1)
        rows = m * n * (n - 1)
        cols = n * m * (m - 1)
        S = (m - 1) * m * (2 * m - 1) // 6 - (m - 1) * m // 2
        diag = 2 * (2 * S + (n - m + 1) * m * (m - 1))
        out.append(str(total - rows - cols - diag))
    sys.stdout.write("\n".join(out) + "\n")
main()
