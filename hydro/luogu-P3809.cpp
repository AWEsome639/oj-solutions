#include <bits/stdc++.h>
using namespace std;

static const int N = 1000001;
static const int SN = N + 5;
static const int DN = 2 * N + 5;

static char str_[SN];
static int rnk_in[SN];   /* initial key per position, 0 sentinel appended at the end */
static int sa[SN];
static int wv[SN];
static int cnt_[SN];
static int wa[DN];       /* rank arrays, doubled size: reads may touch [n, n + j) */
static int wb[DN];

static char inbuf[1 << 21];
static int inlen = 0, inpos = 0;

static inline int gc() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}

static char outbuf[1 << 21];
static int outpos = 0;

static inline void pc(char ch) {
    if (outpos == (int)sizeof(outbuf)) { fwrite(outbuf, 1, outpos, stdout); outpos = 0; }
    outbuf[outpos++] = ch;
}

static inline void pw(int x) {
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) pc(tmp[--t]);
}

/* prefix doubling with counting sort; rr[n-1] must be 0, smaller than every other key */
static void build_sa(int *rr, int *sfa, int n, int m) {
    int i, j, p, *x = wa, *y = wb, *t;
    for (i = 0; i < m; i++) cnt_[i] = 0;
    for (i = 0; i < n; i++) cnt_[x[i] = rr[i]]++;
    for (i = 1; i < m; i++) cnt_[i] += cnt_[i - 1];
    for (i = n - 1; i >= 0; i--) sfa[--cnt_[x[i]]] = i;
    for (j = 1, p = 1; p < n; j <<= 1, m = p) {
        for (p = 0, i = n - j; i < n; i++) y[p++] = i;
        for (i = 0; i < n; i++) if (sfa[i] >= j) y[p++] = sfa[i] - j;
        for (i = 0; i < n; i++) wv[i] = x[y[i]];
        for (i = 0; i < m; i++) cnt_[i] = 0;
        for (i = 0; i < n; i++) cnt_[wv[i]]++;
        for (i = 1; i < m; i++) cnt_[i] += cnt_[i - 1];
        for (i = n - 1; i >= 0; i--) sfa[--cnt_[wv[i]]] = y[i];
        t = x; x = y; y = t;
        x[sfa[0]] = 0;
        p = 1;
        for (i = 1; i < n; i++)
            x[sfa[i]] = (y[sfa[i - 1]] == y[sfa[i]] && y[sfa[i - 1] + j] == y[sfa[i] + j]) ? p - 1 : p++;
    }
}

int main() {
    int len = 0;
    int c = gc();
    while (c >= 0 && (c == '\n' || c == '\r' || c == ' ' || c == '\t')) c = gc();
    while (c >= 0 && c != '\n' && c != '\r' && c != ' ' && c != '\t') {
        if (len < N - 1) str_[len++] = (char)c;
        c = gc();
    }
    if (len == 0) return 0;
    for (int i = 0; i < len; i++) rnk_in[i] = (unsigned char)str_[i];
    rnk_in[len] = 0;
    int n = len + 1;
    build_sa(rnk_in, sa, n, 256);
    for (int i = 1; i < n; i++) {
        if (i > 1) pc(' ');
        pw(sa[i] + 1);
    }
    pc('\n');
    if (outpos > 0) fwrite(outbuf, 1, outpos, stdout);
    return 0;
}
