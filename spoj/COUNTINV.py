import sys
d = sys.stdin.buffer.read().split()
p = 0; out = []
while p < len(d):
    n = int(d[p]); p += 1
    if n == 0:
        break
    a = [int(x) for x in d[p:p+n]]; p += n
    # iterative merge sort count
    cnt = 0
    src = a; dst = [0]*n; width = 1
    while width < n:
        for lo in range(0, n, 2*width):
            mid = min(lo+width, n); hi = min(lo+2*width, n)
            i = lo; j = mid; k = lo
            while i < mid and j < hi:
                if src[i] <= src[j]:
                    dst[k] = src[i]; i += 1
                else:
                    dst[k] = src[j]; j += 1; cnt += mid - i
                k += 1
            while i < mid:
                dst[k] = src[i]; i += 1; k += 1
            while j < hi:
                dst[k] = src[j]; j += 1; k += 1
        src, dst = dst, src
        width *= 2
    out.append(str(cnt))
sys.stdout.write("\n".join(out) + "\n")
