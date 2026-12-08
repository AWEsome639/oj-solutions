// LOJ 10122 「一本通 4.2 练习 1」天才的记忆
// 题意：n 个数，m 次询问，每次问 [A,B] 区间最大值。
// 做法：ST 表（稀疏表）预处理 O(n log n)，单次询问 O(1)。
// 数据：n <= 2e5, m <= 1e4。
#include <cstdio>
#include <algorithm>
#include <vector>

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ], obuf[BUFSZ];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return ibuf[ipos++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)(neg ? -v : v);
    return true;
}

static inline void flushOut() {
    if (opos > 0) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}

static inline void writeInt(long long x) {
    if (opos + 32 > BUFSZ) flushOut();
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[24];
    int len = 0;
    bool neg = x < 0;
    unsigned long long u = neg ? (unsigned long long)(-x) : (unsigned long long)x;
    while (u) { tmp[len++] = (char)('0' + (int)(u % 10)); u /= 10; }
    if (neg) tmp[len++] = '-';
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

int main() {
    int n;
    if (!readInt(n) || n <= 0) { flushOut(); return 0; }

    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) { if (!readInt(a[i])) a[i] = 0; }

    // lg[i] = floor(log2(i))
    std::vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
    int LOG = lg[n] + 1;

    std::vector<std::vector<int> > st(LOG, std::vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) st[0][i] = a[i];
    for (int k = 1; k < LOG; k++) {
        int half = 1 << (k - 1), span = 1 << k;
        for (int i = 1; i + span - 1 <= n; i++)
            st[k][i] = std::max(st[k - 1][i], st[k - 1][i + half]);
    }

    int m = 0;
    readInt(m);
    for (int q = 0; q < m; q++) {
        int A = 1, B = 1;
        if (!readInt(A)) break;
        if (!readInt(B)) break;
        if (A > B) std::swap(A, B);
        if (A < 1) A = 1;
        if (B > n) B = n;
        int k = lg[B - A + 1];
        int ans = std::max(st[k][A], st[k][B - (1 << k) + 1]);
        writeInt(ans);
    }
    flushOut();
    return 0;
}
