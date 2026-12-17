#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 100000 + 5;
static const int MAXNODE = 2200000 + 5;

static int a[MAXN], psum[MAXN], f[MAXN];

// persistent segment tree
static int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
static long long sm[MAXNODE];
static int tot = 0;

static int update(int prev, int l, int r, int pos) {
    int cur = ++tot;
    lc[cur] = lc[prev]; rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + 1;
    sm[cur] = sm[prev] + pos;
    if (l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos);
        else rc[cur] = update(rc[prev], mid + 1, r, pos);
    }
    return cur;
}

// count and sum of values <= k in version difference (R - L)
static int qcnt, roots[100005];
static long long qsum;
static void query(int nr, int nl, int l, int r, int k) {
    if (k < l) return;
    if (r <= k) {
        qcnt += cnt[nr] - cnt[nl];
        qsum += sm[nr] - sm[nl];
        return;
    }
    int mid = (l + r) >> 1;
    query(lc[nr], lc[nl], l, mid, k);
    if (k > mid) query(rc[nr], rc[nl], mid + 1, r, k);
}

int main() {
    // fast input
    static char inbuf[1 << 20];
    size_t inlen = 0, inpos = 0;
    auto readInt = [&]() -> long long {
        // read next integer (may be negative)
        if (inpos >= inlen) { inlen = fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen == 0) return 0; }
        while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9') && inbuf[inpos] != '-') {
            ++inpos;
            if (inpos >= inlen) { inlen = fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen == 0) return 0; }
        }
        bool neg = false;
        if (inbuf[inpos] == '-') { neg = true; ++inpos; }
        long long val = 0;
        while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
            val = val * 10 + (inbuf[inpos] - '0');
            ++inpos;
            if (inpos >= inlen) { inlen = fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen == 0) break; }
        }
        return neg ? -val : val;
    };

    int n = (int)readInt();
    for (int i = 1; i <= n; ++i) {
        a[i] = (int)readInt();
        psum[i] = psum[i - 1] ^ a[i];
    }
    // compute f[l]
    const int INF = n + 1;
    static int best[31][2];
    for (int h = 0; h < 31; ++h) { best[h][0] = INF; best[h][1] = INF; }
    for (int l = n; l >= 1; --l) {
        if (l <= n - 1) {
            int v = a[l + 1];
            if (v != 0) {
                int h = 31 - __builtin_clz((unsigned)v);
                int bit = (psum[l] >> h) & 1;
                best[h][bit] = l;
            }
        }
        int b = psum[l - 1];
        int res = n;
        for (int h = 0; h < 31; ++h) {
            int k = best[h][((b >> h) & 1) ^ 1];
            if (k < res) res = k;
        }
        f[l] = res;
    }
    // persistent segment tree over f values [1..n]
    roots[0] = 0;
    for (int i = 1; i <= n; ++i) roots[i] = update(roots[i - 1], 1, n, f[i]);

    int m = (int)readInt();
    long long last = 0;
    static char outbuf[1 << 20];
    int outlen = 0;
    auto emit = [&](long long val) {
        char tmp[24]; int tl = 0;
        if (val == 0) tmp[tl++] = '0';
        while (val > 0) { tmp[tl++] = (char)('0' + val % 10); val /= 10; }
        if (outlen + tl + 1 > (int)sizeof(outbuf)) { fwrite(outbuf, 1, outlen, stdout); outlen = 0; }
        for (int i = tl - 1; i >= 0; --i) outbuf[outlen++] = tmp[i];
        outbuf[outlen++] = '\n';
    };
    for (int qi = 0; qi < m; ++qi) {
        long long x = readInt(), y = readInt();
        long long xm = x % n; if (xm < 0) xm += n;
        long long ym = y % n; if (ym < 0) ym += n;
        long long lm = last % n;
        int L = (int)((xm + lm) % n) + 1;
        int R = (int)((ym + lm) % n) + 1;
        if (L > R) { int t = L; L = R; R = t; }
        long long len = R - L + 1;
        long long ans = len * (len + 1) / 2;
        if (R > 1) {
            qcnt = 0; qsum = 0;
            query(roots[R], roots[L - 1], 1, n, R - 1);
            ans -= (long long)R * qcnt - qsum;
        }
        emit(ans);
        last = ans;
    }
    if (outlen) fwrite(outbuf, 1, outlen, stdout);
    return 0;
}
