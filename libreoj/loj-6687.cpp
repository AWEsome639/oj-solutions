#include <cstdio>

static int isqrt_int(int v) {
    int r = 0;
    while ((long long)(r + 1) * (r + 1) <= v) ++r;
    return r;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int D;
        scanf("%d", &D);
        int a0 = isqrt_int(D);
        if ((long long)a0 * a0 == D) {
            printf("0 0\n");
            continue;
        }
        // continued fraction period of sqrt(D)
        int m = 0, d = 1, a = a0, len = 0;
        do {
            m = d * a - m;
            d = (D - m * m) / d;
            a = (a0 + m) / d;
            ++len;
        } while (a != 2 * a0);
        int need = (len % 2 == 0) ? len - 1 : 2 * len - 1;
        __int128 p0 = 0, p1 = 1, q0 = 1, q1 = 0;
        int m2 = 0, d2 = 1, a2 = a0;
        for (int k = 0; k <= need; ++k) {
            __int128 p = (__int128)a2 * p1 + p0;
            __int128 q = (__int128)a2 * q1 + q0;
            p0 = p1;
            p1 = p;
            q0 = q1;
            q1 = q;
            if (k == need) break;
            m2 = d2 * a2 - m2;
            d2 = (D - m2 * m2) / d2;
            a2 = (a0 + m2) / d2;
        }
        char buf[160];
        int idx = 0;
        __int128 x = p1, y = q1;
        char tmp[64];
        int ti = 0;
        do {
            tmp[ti++] = char('0' + (int)(x % 10));
            x /= 10;
        } while (x);
        while (ti) buf[idx++] = tmp[--ti];
        buf[idx++] = ' ';
        char tmp2[64];
        ti = 0;
        do {
            tmp2[ti++] = char('0' + (int)(y % 10));
            y /= 10;
        } while (y);
        while (ti) buf[idx++] = tmp2[--ti];
        buf[idx] = 0;
        puts(buf);
    }
    return 0;
}
