#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef __int128 i128;

static int n, q;
static vector<int> a;
static int sz;
struct Tag { ll k; i128 A, B; bool hasG; i128 G0, G1, D; };
static vector<Tag> tg;
static vector<ll> Aval, Gval;

static inline void compose(Tag& T, const Tag& U) {
    ll nk = T.k + (T.hasG ? 0 : U.k);
    i128 nA = T.A + U.A + (T.hasG ? (i128)U.k * T.G0 : (i128)U.k * T.D);
    i128 nB = T.B + U.B + (T.hasG ? (i128)U.k * T.G1 : (i128)0);
    bool nHas; i128 nG0, nG1, nD;
    if (U.hasG) { nHas = true; nG0 = U.G0; nG1 = U.G1; nD = 0; }
    else if (T.hasG) { nHas = true; nG0 = T.G0 + U.D; nG1 = T.G1; nD = 0; }
    else { nHas = false; nG0 = 0; nG1 = 0; nD = T.D + U.D; }
    T.k = nk; T.A = nA; T.B = nB; T.hasG = nHas; T.G0 = nG0; T.G1 = nG1; T.D = nD;
}
static inline void applyLeaf(int pos, const Tag& U) {
    ll g = Gval[pos];
    i128 na = (i128)Aval[pos] + (i128)U.k * g + U.A + U.B * pos;
    if (U.hasG) Gval[pos] = (ll)(U.G0 + U.G1 * pos);
    else Gval[pos] = (ll)((i128)g + U.D);
    Aval[pos] = (ll)na;
}
static inline void applyTag(int node, const Tag& U) {
    if (node >= sz) applyLeaf(node - sz + 1, U);
    else compose(tg[node], U);
}
static inline void push(int node) {
    Tag& t = tg[node];
    if (t.k == 0 && t.A == 0 && t.B == 0 && !t.hasG && t.D == 0) return;
    applyTag(2 * node, t);
    applyTag(2 * node + 1, t);
    t.k = 0; t.A = 0; t.B = 0; t.hasG = false; t.G0 = 0; t.G1 = 0; t.D = 0;
}
static void rangeApply(int node, int nl, int nr, int ql, int qr, const Tag& U) {
    if (ql <= nl && nr <= qr) { applyTag(node, U); return; }
    push(node);
    int mid = (nl + nr) >> 1;
    if (ql <= mid) rangeApply(2 * node, nl, mid, ql, qr, U);
    if (qr > mid) rangeApply(2 * node + 1, mid + 1, nr, ql, qr, U);
}
static ll pointQuery(int pos) {
    int node = 1, nl = 1, nr = sz;
    while (node < sz) {
        push(node);
        int mid = (nl + nr) >> 1;
        if (pos <= mid) { node = 2 * node; nr = mid; }
        else { node = 2 * node + 1; nl = mid + 1; }
    }
    return Aval[pos];
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    vector<vector<int>> qs(n + 1);
    vector<int> ql(q);
    for (int i = 0; i < q; i++) {
        int l, r; scanf("%d %d", &l, &r);
        ql[i] = l;
        qs[r].push_back(i);
    }
    sz = 1; while (sz < n) sz <<= 1;
    tg.assign(2 * sz, Tag{0, 0, 0, false, 0, 0, 0});
    Aval.assign(sz + 2, 0);
    Gval.assign(sz + 2, 0);
    vector<ll> ans(q, 0);
    vector<int> stk;
    vector<ll> contrib;
    ll popSum = 0;
    for (int r = 1; r <= n; r++) {
        popSum = 0;
        while (!stk.empty() && a[stk.back()] >= a[r]) {
            popSum += contrib.back();
            contrib.pop_back();
            stk.pop_back();
        }
        int sj = stk.empty() ? 0 : stk.back();
        ll cn = (ll)a[r] * (ll)(r - sj);
        contrib.push_back(cn);
        stk.push_back(r);
        ll C = cn - popSum;
        if (sj >= 1) {
            Tag U{1, (i128)C, 0, false, 0, 0, (i128)C};
            rangeApply(1, 1, sz, 1, sj, U);
        }
        i128 c0 = (i128)a[r] * (r + 1);
        i128 c1 = -(i128)a[r];
        Tag V{0, c0, c1, true, c0, c1, 0};
        rangeApply(1, 1, sz, sj + 1, r, V);
        for (int qi : qs[r]) ans[qi] = pointQuery(ql[qi]);
    }
    for (int i = 0; i < q; i++) printf("%lld\n", ans[i]);
    return 0;
}
