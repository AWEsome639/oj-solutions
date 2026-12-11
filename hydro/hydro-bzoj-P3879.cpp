#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static const long long MOD = 23333333333333333LL;

static int n, m;
static char s[MAXN];
static int sa[MAXN], rk[MAXN], oldrk[MAXN * 2], id_[MAXN], cnt_[MAXN];
static int ht[MAXN], lg2_[MAXN];
static int stbuf[20 * MAXN];
static int *stp[20];
static int pos_[3000005], rkpos_[MAXN], lcpv[MAXN], mstk[MAXN];

static const int IBUF = 1 << 20;
static char ibuf[IBUF];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (!ilen) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static char obuf[IBUF];
static int opos = 0;
static inline void oflush() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void putLL(long long x) {
    char t[32]; int k = 0;
    if (x == 0) t[k++] = '0';
    while (x > 0) { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; }
    if (opos + k + 1 > IBUF) oflush();
    while (k > 0) obuf[opos++] = t[--k];
    obuf[opos++] = '\n';
}

static void buildSA() {
    int sigma = 256;
    memset(cnt_, 0, sizeof(int) * (sigma + 1));
    for (int i = 1; i <= n; i++) cnt_[rk[i] = (unsigned char)s[i]]++;
    for (int i = 1; i <= sigma; i++) cnt_[i] += cnt_[i - 1];
    for (int i = n; i >= 1; i--) sa[cnt_[rk[i]]--] = i;
    int classes = sigma;
    for (int w = 1; ; w <<= 1) {
        if (w >= n) break;
        int p = 0;
        for (int i = n - w + 1; i <= n; i++) id_[++p] = i;
        for (int i = 1; i <= n; i++) if (sa[i] > w) id_[++p] = sa[i] - w;
        memset(cnt_, 0, sizeof(int) * (classes + 1));
        for (int i = 1; i <= n; i++) cnt_[rk[id_[i]]]++;
        for (int i = 1; i <= classes; i++) cnt_[i] += cnt_[i - 1];
        for (int i = n; i >= 1; i--) sa[cnt_[rk[id_[i]]]--] = id_[i];
        memcpy(oldrk, rk, sizeof(int) * (n + 1));
        int nc = 0;
        for (int i = 1; i <= n; i++) {
            if (oldrk[sa[i]] == oldrk[sa[i - 1]] &&
                oldrk[sa[i] + w] == oldrk[sa[i - 1] + w]) rk[sa[i]] = nc;
            else rk[sa[i]] = ++nc;
        }
        classes = nc;
        if (nc == n) break;
    }
}

static void buildHeight() {
    for (int i = 1; i <= n; i++) rk[sa[i]] = i;
    int k = 0;
    for (int i = 1; i <= n; i++) {
        if (rk[i] == 1) { k = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + k <= n && j + k <= n && s[i + k] == s[j + k]) k++;
        ht[rk[i]] = k;
        if (k) k--;
    }
}

static void buildRMQ() {
    lg2_[1] = 0;
    for (int i = 2; i <= n; i++) lg2_[i] = lg2_[i >> 1] + 1;
    int K = lg2_[n] + 1;
    stp[0] = stbuf;
    for (int i = 1; i <= n; i++) stp[0][i] = ht[i];
    for (int k = 1; k < K; k++) {
        stp[k] = stbuf + (size_t)k * MAXN;
        int half = 1 << (k - 1), span = 1 << k;
        for (int i = 1; i + span - 1 <= n; i++)
            stp[k][i] = min(stp[k - 1][i], stp[k - 1][i + half]);
    }
}

static inline int lcpQuery(int r1, int r2) {
    int len = r2 - r1;
    int k = lg2_[len];
    return min(stp[k][r1 + 1], stp[k][r2 - (1 << k) + 1]);
}

int main() {
    n = readInt(); m = readInt();
    if (n <= 0) return 0;
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    for (int i = 1; i <= n; i++) { s[i] = (char)c; c = gc(); }

    buildSA();
    buildHeight();
    buildRMQ();

    for (int qi = 0; qi < m; qi++) {
        int t = readInt();
        if (t <= 0) { putLL(0); continue; }
        for (int i = 0; i < t; i++) pos_[i] = readInt();
        sort(pos_, pos_ + t);
        int k = (int)(unique(pos_, pos_ + t) - pos_);
        if (k <= 1) { putLL(0); continue; }
        for (int i = 0; i < k; i++) rkpos_[i] = rk[pos_[i]];
        sort(rkpos_, rkpos_ + k);
        for (int i = 1; i < k; i++) lcpv[i] = lcpQuery(rkpos_[i - 1], rkpos_[i]);
        long long ans = 0;
        int sp = 0;
        for (int i = 1; i < k; i++) {
            while (sp > 0 && lcpv[mstk[sp - 1]] >= lcpv[i]) {
                int j = mstk[--sp];
                int left = sp > 0 ? mstk[sp - 1] : 0;
                ans = (ans + (long long)lcpv[j] * (j - left) * (i - j)) % MOD;
            }
            mstk[sp++] = i;
        }
        while (sp > 0) {
            int j = mstk[--sp];
            int left = sp > 0 ? mstk[sp - 1] : 0;
            ans = (ans + (long long)lcpv[j] * (j - left) * (k - j)) % MOD;
        }
        putLL(ans);
    }
    oflush();
    return 0;
}
