import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n, a, b, v = map(int, data[:4])
    if a == 1:
        ans = min(n, v // b)
        print(ans)
        return
    k = 0
    cap = v
    while k < n:
        if cap >= (n - k) * b:
            break
        cap *= a
        k += 1
    print(n - k)

main()
