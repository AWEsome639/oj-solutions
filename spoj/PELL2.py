import math
import sys
try:
    sys.set_int_max_str_digits(0)
except AttributeError:
    pass

def solve_pell(d):
    a0 = int(math.isqrt(d))
    if a0 * a0 == d:
        return None
    m, dk, a = 0, 1, a0
    num1, num = 1, a0
    den1, den = 0, 1
    prev_num, prev_den = 0, 0
    while True:
        m = dk * a - m
        dk = (d - m * m) // dk
        a = (a0 + m) // dk
        prev_num, prev_den = num, den
        num1, num = num, a * num + num1
        den1, den = den, a * den + den1
        if a == 2 * a0:
            if num * num - d * den * den == 1:
                return num, den
            if prev_num and prev_num * prev_num - d * prev_den * prev_den == 1:
                return prev_num, prev_den

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    for i in range(1, t + 1):
        r = solve_pell(int(data[i]))
        if r is None:
            out.append("-1")
        else:
            out.append(str(r[0]) + " " + str(r[1]))
    sys.stdout.write("\n".join(out) + "\n")

if __name__ == "__main__":
    main()
