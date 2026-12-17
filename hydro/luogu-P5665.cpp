#include <bits/stdc++.h>

static const int IBUF = 1 << 16;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

static inline long long readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static void printInt128(__int128 v) {
    if (v == 0) { putchar('0'); putchar('\n'); return; }
    char buf[64];
    int len = 0;
    while (v > 0) { buf[len++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (len > 0) putchar(buf[--len]);
    putchar('\n');
}

int main(void) {
    int n = (int)readInt();
    int type = (int)readInt();

    long long *s = (long long *)malloc(sizeof(long long) * ((size_t)n + 1));
    int *pre = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    int *q = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    if (s == NULL || pre == NULL || q == NULL) return 1;

    if (type == 0) {
        long long cur = 0;
        s[0] = 0;
        for (int i = 1; i <= n; i++) {
            long long a = readInt();
            cur += a;
            s[i] = cur;
        }
    } else {
        long long x = readInt(), y = readInt(), z = readInt();
        unsigned long long b1 = (unsigned long long)readInt();
        unsigned long long b2 = (unsigned long long)readInt();
        int m = (int)readInt();
        int *pp = (int *)malloc(sizeof(int) * (size_t)m);
        int *lo = (int *)malloc(sizeof(int) * (size_t)m);
        int *hi = (int *)malloc(sizeof(int) * (size_t)m);
        if (pp == NULL || lo == NULL || hi == NULL) return 1;
        for (int j = 0; j < m; j++) {
            pp[j] = (int)readInt();
            lo[j] = (int)readInt();
            hi[j] = (int)readInt();
        }
        int cj = 0;
        unsigned long long bp2 = b1, bp1 = b2;
        long long cur = 0;
        s[0] = 0;
        for (int i = 1; i <= n; i++) {
            unsigned long long b;
            if (i == 1) {
                b = b1;
            } else if (i == 2) {
                b = b2;
            } else {
                b = ((unsigned long long)x * bp1 + (unsigned long long)y * bp2 + (unsigned long long)z) & 0x3FFFFFFFULL;
                bp2 = bp1;
                bp1 = b;
            }
            while (pp[cj] < i) cj++;
            unsigned long long range = (unsigned long long)hi[cj] - (unsigned long long)lo[cj] + 1ULL;
            long long a = (long long)(b % range) + (long long)lo[cj];
            cur += a;
            s[i] = cur;
        }
        free(pp); free(lo); free(hi);
    }

    int head = 0, tail = 0;
    q[0] = 0;
    pre[0] = 0;
    for (int i = 1; i <= n; i++) {
        while (head < tail && s[i] - s[q[head + 1]] >= s[q[head + 1]] - s[pre[q[head + 1]]]) head++;
        int p = q[head];
        pre[i] = p;
        long long ki = 2 * s[i] - s[p];
        while (head <= tail && 2 * s[q[tail]] - s[pre[q[tail]]] >= ki) tail--;
        q[++tail] = i;
    }

    __int128 ans = 0;
    int i = n;
    while (i > 0) {
        long long w = s[i] - s[pre[i]];
        ans += (__int128)w * (__int128)w;
        i = pre[i];
    }
    printInt128(ans);

    free(s); free(pre); free(q);
    return 0;
}
