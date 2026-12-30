#include <cstdio>

static int steps[1005];   /* steps[x] = breakings to reach 1 from x, -1 if unhappy */

static int brk(long long x) {
    int s = 0;
    while (x > 0) { int d = (int)(x % 10); s += d * d; x /= 10; }
    return s;
}

int main() {
    for (int i = 0; i <= 1004; i++) steps[i] = -2;   /* unknown */
    steps[1] = 0;
    for (int i = 0; i <= 1004; i++) {
        int x = i, cnt = 0;
        while (x != 1 && x <= 1004 && steps[x] == -2 && cnt <= 1005) { x = brk(x); cnt++; }
        if (x == 1) steps[i] = cnt;
        else if (x <= 1004 && steps[x] >= 0) steps[i] = cnt + steps[x];
        else steps[i] = -1;
    }
    steps[1] = 0;

    static char ob[1 << 25];
    size_t oi = 0;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N;
        scanf("%lld", &N);
        int b = brk(N);
        int res = (steps[b] >= 0) ? steps[b] + 1 : -1;
        if (res == -1) { ob[oi++] = '-'; ob[oi++] = '1'; }
        else {
            char tmp[16]; int m = 0;
            if (res == 0) tmp[m++] = '0';
            while (res > 0) { tmp[m++] = (char)('0' + res % 10); res /= 10; }
            while (m > 0) ob[oi++] = tmp[--m];
        }
        ob[oi++] = '\n';
        if (oi > (1 << 25) - 64) { fwrite(ob, 1, oi, stdout); oi = 0; }
    }
    fwrite(ob, 1, oi, stdout);
    return 0;
}
