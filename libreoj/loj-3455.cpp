#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int N;
static int birthPos[200005];
static int bitArr[200005];

static char inBuf[1 << 20];
static int inIdx = 0, inSize = 0;
inline int readChar() {
    if (inIdx >= inSize) {
        inSize = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inIdx = 0;
        if (inSize <= 0) return -1;
    }
    return (unsigned char)inBuf[inIdx++];
}
inline long long nextLong() {
    int c = readChar();
    while (c <= ' ' && c != -1) c = readChar();
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}

inline void bitAdd(int i, int v) { for (; i <= N; i += i & -i) bitArr[i] += v; }
inline int bitKth(int k) {
    int pos = 0;
    int pw = 1;
    while ((pw << 1) <= N) pw <<= 1;
    for (int d = pw; d; d >>= 1) {
        int np = pos + d;
        if (np <= N && bitArr[np] < k) { pos = np; k -= bitArr[np]; }
    }
    return pos + 1;
}

static const int MAXNODE = 4500000;
static int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
static int root[200005];
static int nodes = 0;

int insertIter(int prev, int pos) {
    int cur = ++nodes;
    lc[cur] = lc[prev]; rc[cur] = rc[prev]; cnt[cur] = cnt[prev] + 1;
    int node = cur, l = 1, r = N;
    while (l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            int old = lc[prev];
            int child = ++nodes;
            lc[child] = lc[old]; rc[child] = rc[old]; cnt[child] = cnt[old] + 1;
            lc[node] = child;
            node = child; prev = old; r = mid;
        } else {
            int old = rc[prev];
            int child = ++nodes;
            lc[child] = lc[old]; rc[child] = rc[old]; cnt[child] = cnt[old] + 1;
            rc[node] = child;
            node = child; prev = old; l = mid + 1;
        }
    }
    return cur;
}

inline int kthIter(int rt, int k) {
    int node = rt, l = 1, r = N;
    while (l != r) {
        int mid = (l + r) >> 1;
        int left = lc[node];
        if (k <= cnt[left]) { node = left; r = mid; }
        else { k -= cnt[left]; node = rc[node]; l = mid + 1; }
    }
    return l;
}

inline int prefixCountIter(int rt, int pos) {
    int node = rt, l = 1, r = N, res = 0;
    while (node && l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) { node = lc[node]; r = mid; }
        else { res += cnt[lc[node]]; node = rc[node]; l = mid + 1; }
    }
    if (node) res += cnt[node];
    return res;
}

static vector<int> rmq;
static int rmqBase;
void rmqBuild() {
    rmqBase = 1;
    while (rmqBase < N) rmqBase <<= 1;
    rmq.assign(2 * rmqBase, INT_MAX);
    for (int i = 1; i <= N; ++i) rmq[rmqBase + i - 1] = birthPos[i];
    for (int i = rmqBase - 1; i >= 1; --i) rmq[i] = min(rmq[i << 1], rmq[i << 1 | 1]);
}
inline int rmqQuery(int l, int r) {
    int res = INT_MAX;
    int a = rmqBase + l - 1, b = rmqBase + r - 1;
    while (a <= b) {
        if (a & 1) res = min(res, rmq[a++]);
        if (!(b & 1)) res = min(res, rmq[b--]);
        a >>= 1; b >>= 1;
    }
    return res;
}

inline int getLayer(ll id) {
    ll l = (ll)((sqrt((double)8.0 * id + 1.0) - 1.0) / 2.0);
    while ((l + 1) * (l + 2) / 2 < id) ++l;
    while (l * (l + 1) / 2 >= id) --l;
    return (int)(l + 1);
}

int main() {
    int n = (int)nextLong();
    int q = (int)nextLong();
    int t = (int)nextLong();
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = nextLong();
    N = n + 1;
    for (int i = 1; i <= N; ++i) bitArr[i] = i & -i;
    for (int k = n; k >= 1; --k) {
        ll b = a[k] - (ll)k * (k - 1) / 2;
        int pos = bitKth((int)(b + 1));
        birthPos[pos] = k + 1;
        bitAdd(pos, -1);
    }
    static int posOfBirth[200005];
    for (int p = 1; p <= N; ++p) {
        if (birthPos[p] == 0) birthPos[p] = 1;
        posOfBirth[birthPos[p]] = p;
    }
    rmqBuild();
    root[0] = 0;
    for (int k = 1; k <= N; ++k) root[k] = insertIter(root[k - 1], posOfBirth[k]);

    ll total = (ll)(n + 1) * (n + 2) / 2;
    ll z = 0;
    string out;
    out.reserve((size_t)q * 12);
    char tb[24];
    for (int i = 0; i < q; ++i) {
        ll xu = nextLong(), yu = nextLong();
        ll x = ((xu - 1 + (ll)t * z) % total + total) % total + 1;
        ll y = ((yu - 1 + (ll)t * z) % total + total) % total + 1;
        int lx = getLayer(x), ly = getLayer(y);
        int jx = (int)(x - (ll)lx * (lx - 1) / 2);
        int jy = (int)(y - (ll)ly * (ly - 1) / 2);
        int px = kthIter(root[lx], jx);
        int py = kthIter(root[ly], jy);
        int m = lx < ly ? lx : ly;
        int lo = px < py ? px : py;
        int kstar;
        if (px == py) {
            kstar = m;
        } else {
            int hi = px > py ? px : py;
            int bm = rmqQuery(lo + 1, hi);
            kstar = m < bm - 1 ? m : bm - 1;
        }
        int j = prefixCountIter(root[kstar], lo);
        ll ans = (ll)kstar * (kstar - 1) / 2 + j;
        z = ans;
        int len = 0;
        if (ans == 0) tb[len++] = '0';
        while (ans > 0) { tb[len++] = (char)('0' + ans % 10); ans /= 10; }
        while (len > 0) out.push_back(tb[--len]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
