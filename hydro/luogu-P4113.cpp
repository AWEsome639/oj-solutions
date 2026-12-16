#include <bits/stdc++.h>

/* Fast input */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 22, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)ibuf[ipos++];
}

static inline int readInt(void) {
    int ch = gc();
    while (ch != -1 && (ch < '0' || ch > '9')) ch = gc();
    int x = 0;
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - '0');
        ch = gc();
    }
    return x;
}

/* Fast output */
static char obuf[1 << 22];
static int opos = 0;

static inline void writeInt(int x) {
    if (x == 0) {
        obuf[opos++] = '0';
    } else {
        char tmp[12];
        int t = 0;
        while (x > 0) {
            tmp[t++] = (char)('0' + (x % 10));
            x /= 10;
        }
        while (t > 0) obuf[opos++] = tmp[--t];
    }
    obuf[opos++] = '\n';
    if (opos >= (1 << 22) - 16) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
}

static const int MAXN = 2000005;

static int a[MAXN];
static int prv[MAXN];    /* previous occurrence of the same color */
static int prv2[MAXN];   /* second previous occurrence of the same color */
static int lastpos[MAXN];
static int last2pos[MAXN];

/* buckets: positions whose prv[] is l, and positions whose prv2[] is l */
static int headAdd[MAXN];
static int nxtAdd[MAXN];
static int headRem[MAXN];
static int nxtRem[MAXN];

/* queries grouped by their left endpoint l */
static int headQ[MAXN];
static int nxtQ[MAXN];
static int qr[MAXN];
static int ans[MAXN];

static int bit[MAXN];
static int nn;

static inline void bitAdd(int i, int v) {
    for (; i <= nn; i += i & (-i)) bit[i] += v;
}

static inline int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bit[i];
    return s;
}

int main(void) {
    int n = readInt();
    int c = readInt();
    int m = readInt();
    (void)c;
    nn = n;

    for (int i = 1; i <= n; ++i) a[i] = readInt();

    /* compute prv[i] and prv2[i] for every position */
    for (int i = 1; i <= n; ++i) {
        int col = a[i];
        prv[i] = lastpos[col];
        prv2[i] = last2pos[col];
        last2pos[col] = lastpos[col];
        lastpos[col] = i;
    }

    /* Position i is counted for a left endpoint l iff
       prv2[i] < l <= prv[i], so its active interval is
       [prv2[i] + 1, prv[i]]. Sweeping l downward, insert i
       at l = prv[i] and erase it when l reaches prv2[i]. */
    for (int i = 1; i <= n; ++i) {
        if (prv[i] > 0) {
            nxtAdd[i] = headAdd[prv[i]];
            headAdd[prv[i]] = i;
        }
        if (prv2[i] > 0) {
            nxtRem[i] = headRem[prv2[i]];
            headRem[prv2[i]] = i;
        }
    }

    for (int q = 1; q <= m; ++q) {
        int l = readInt();
        int r = readInt();
        qr[q] = r;
        nxtQ[q] = headQ[l];
        headQ[l] = q;
    }

    /* sweep the left endpoint from right to left */
    for (int l = n; l >= 1; --l) {
        for (int i = headRem[l]; i != 0; i = nxtRem[i]) bitAdd(i, -1);
        for (int i = headAdd[l]; i != 0; i = nxtAdd[i]) bitAdd(i, 1);
        if (headQ[l] != 0) {
            /* all queries of this group share the left endpoint,
               so the prefix sum up to l - 1 is computed once */
            int base = bitSum(l - 1);
            for (int q = headQ[l]; q != 0; q = nxtQ[q]) {
                ans[q] = bitSum(qr[q]) - base;
            }
        }
    }

    for (int q = 1; q <= m; ++q) writeInt(ans[q]);
    if (opos > 0) fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
