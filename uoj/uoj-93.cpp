// UOJ #93 上帝之手 -- 标准 IO
// 模型: f_{c..b}(s) = min(s + S_b - S_{c-1}, S_b + min_{j in [c,b]} w_j),  w_j = l_j - S_j
// type1: S_b + min_{j in [b-k,b]} w_j
// type2: 二分最大 c 使 h(c) = S_{c-1} + min_{[c,b]} w <= x0, 答案 = S_b + max(B_{c0}, x0 - S_{c0})
// type3: 1 + #{ i in [a-1,b-2] : w_i < min_{j in [i+1,b]} w_j }
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cassert>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline bool readInt(ll &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}
static char obuf[1 << 22];
static int opos = 0;
static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void writeInt(ll x) {
    if (opos > (1 << 22) - 32) flushOut();
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    char tmp[24]; int t = 0;
    while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

static int N;                 // leaves: pos 1..N  <->  w[0..N-1]  (N = n+1)
static ll *mn; static int *cnt; static ll *w;

static int calc(int v, int l, int r, ll X) {
    if (mn[v] >= X) return 0;
    if (l == r) return 1;
    int mid = (l + r) >> 1, lc = v << 1, rc = (v << 1) | 1;
    if (mn[rc] >= X) return calc(lc, l, mid, X);
    return calc(rc, mid + 1, r, X) + (cnt[v] - cnt[rc]);
}
static void build(int v, int l, int r) {
    if (l == r) { mn[v] = w[l - 1]; cnt[v] = 1; return; }
    int mid = (l + r) >> 1;
    build(v << 1, l, mid); build((v << 1) | 1, mid + 1, r);
    mn[v] = min(mn[v << 1], mn[(v << 1) | 1]);
    cnt[v] = cnt[(v << 1) | 1] + calc(v << 1, l, mid, mn[(v << 1) | 1]);
}
static void upd(int v, int l, int r, int p, ll val) {
    if (l == r) { mn[v] = val; cnt[v] = 1; return; }
    int mid = (l + r) >> 1;
    if (p <= mid) upd(v << 1, l, mid, p, val); else upd((v << 1) | 1, mid + 1, r, p, val);
    mn[v] = min(mn[v << 1], mn[(v << 1) | 1]);
    cnt[v] = cnt[(v << 1) | 1] + calc(v << 1, l, mid, mn[(v << 1) | 1]);
}
static ll qmin(int v, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mn[v];
    int mid = (l + r) >> 1; ll res = INF;
    if (ql <= mid) { ll t = qmin(v << 1, l, mid, ql, qr); if (t < res) res = t; }
    if (qr > mid) { ll t = qmin((v << 1) | 1, mid + 1, r, ql, qr); if (t < res) res = t; }
    return res;
}
static int qrec(int v, int l, int r, int ql, int qr, ll &X) {
    if (ql <= l && r <= qr) { int c = calc(v, l, r, X); if (mn[v] < X) X = mn[v]; return c; }
    int mid = (l + r) >> 1, res = 0;
    if (qr > mid) res += qrec((v << 1) | 1, mid + 1, r, ql, qr, X);
    if (ql <= mid) res += qrec(v << 1, l, mid, ql, qr, X);
    return res;
}

int main() {
    ll nn, mm;
    if (!readInt(nn)) return 0;
    readInt(mm);
    int n = (int)nn; ll m = mm;
    assert(n >= 1 && m >= 0);
    static ll d[100005], S[100005], l[100005];
    for (int i = 1; i <= n; i++) { readInt(d[i]); assert(d[i] >= 0); }
    S[0] = 0;
    for (int i = 1; i <= n; i++) S[i] = S[i - 1] + d[i];
    for (int i = 0; i <= n; i++) { readInt(l[i]); assert(l[i] >= 0); }
    N = n + 1;
    w = (ll *)malloc(sizeof(ll) * (N + 1));
    mn = (ll *)malloc(sizeof(ll) * 4 * (N + 2));
    cnt = (int *)malloc(sizeof(int) * 4 * (N + 2));
    for (int i = 0; i <= n; i++) w[i] = l[i] - S[i];
    build(1, 1, N);

    for (ll op = 0; op < m; op++) {
        ll type; readInt(type);
        ll t = type;
        if (t == 0) {
            ll u, x; readInt(u); readInt(x);
            assert(0 <= u && u <= n);
            upd(1, 1, N, (int)u + 1, x - S[(int)u]);
        } else if (t == 1) {
            ll a, b, k; readInt(a); readInt(b); readInt(k);
            assert(1 <= a && a <= b && b <= n && 1 <= k && k <= b - a + 1);
            ll lo = (int)(b - k);   // w index lower bound
            ll res = qmin(1, 1, N, (int)lo + 1, (int)b + 1);
            writeInt(S[b] + res);
        } else if (t == 2) {
            ll a, b, x0; readInt(a); readInt(b); readInt(x0);
            assert(1 <= a && a <= b && b <= n && 0 <= x0);
            // largest c in [a,b] with S[c-1] + min_{[c,b]} w <= x0
            int lo = (int)a, hi = (int)b, c0 = -1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                ll h = S[mid - 1] + qmin(1, 1, N, mid + 1, (int)b + 1);
                if (h <= x0) { c0 = mid; lo = mid + 1; } else hi = mid - 1;
            }
            ll ans;
            if (c0 < 0) ans = x0 - S[(int)a - 1];
            else {
                ll B = qmin(1, 1, N, c0 + 1, (int)b + 1);
                if (c0 < b) ans = max(B, x0 - S[c0]);
                else ans = B;
            }
            writeInt(S[b] + ans);
        } else {
            ll a, b; readInt(a); readInt(b);
            assert(1 <= a && a <= b && b <= n);
            ll ans = 1;
            if (a < b) {
                ll X = qmin(1, 1, N, (int)(b - 1) + 1, (int)b + 1); // min(w[b-1], w[b])
                ans += qrec(1, 1, N, (int)(a - 1) + 1, (int)(b - 2) + 1, X);
            }
            writeInt(ans);
        }
    }
    flushOut();
    return 0;
}
