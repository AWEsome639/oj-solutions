// UOJ #414 【APIO2018】新家  -- O((n+q) log n)
// 标准 IO。做法: 按年份扫描, 维护"每种类型相邻在营商店"构成的 gap 集合。
// 对询问点 l: ans = max_t nearest_t(l) = max_gap min(l-u_g, v_g-l)
//   令 M(T) = max{v_g | u_g <= T};  ans = l - T*,  T* = min{T : M(T)+T >= 2l}
//   T* = min( u[j*], 2l - P[j*-1] ), j* = 第一个使 P[j]+u[j] >= 2l 的下标
// 某类型当年无在营商店 => -1 (单独维护 zero 计数)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <queue>
#include <cstdint>

using namespace std;

typedef long long ll;
static const ll NINF = -400000000000000000LL;  // 左哨兵 u
static const ll POS  =  400000000000000000LL;  // 右哨兵 v

static int n, K, qn;

struct Shop { int x, t; int a, b; };
static vector<Shop> shop_;
static vector<int> byA, byB;

static int m;                 // u 坐标数
static vector<int> us;        // u 坐标 (升序): us[0] = NINF(用 -1 标记), 其余为商店x
static vector<ll> uval;       // 实际数值
static int sz;                // 线段树叶子数
static vector<ll> seg;        // 每叶: 该 u 下所有 gap 的 v 最大值
static vector<multiset<ll> > gv;   // 每个 u 下的 v 多重集

static vector<int> cnt;       // 每类型在营数
static int zeroTypes;
static vector<multiset<int> > S;   // 每类型在营 x 多重集

static inline int uidx(ll u) {
    if (u == NINF) return 0;
    int p = (int)(lower_bound(us.begin() + 1, us.end(), (int)u) - us.begin());
    return p;
}

static void addGap(ll u, ll v) {
    int i = uidx(u);
    gv[i].insert(v);
    ll mx = *gv[i].rbegin();
    int p = i + sz;
    seg[p] = mx;
    for (p >>= 1; p; p >>= 1) seg[p] = seg[p << 1] > seg[p << 1 | 1] ? seg[p << 1] : seg[p << 1 | 1];
}
static void delGap(ll u, ll v) {
    int i = uidx(u);
    multiset<ll>::iterator it = gv[i].find(v);
    gv[i].erase(it);
    ll mx = gv[i].empty() ? NINF : *gv[i].rbegin();
    int p = i + sz;
    seg[p] = mx;
    for (p >>= 1; p; p >>= 1) seg[p] = seg[p << 1] > seg[p << 1 | 1] ? seg[p << 1] : seg[p << 1 | 1];
}

// 找第一个 j 使 P[j] + u[j] >= target, P[j]=max v over u<=u[j]; 返回 (j, P[j-1])
static int findJ;
static ll findPre;
static void descend(int node, int lo, int hi, ll IN, ll target) {
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        ll pm = seg[node << 1] > IN ? seg[node << 1] : IN;   // P[mid]
        ll uv = uval[mid];
        if (pm + uv >= target) { node = node << 1; hi = mid; }
        else { IN = pm; node = node << 1 | 1; lo = mid + 1; }
    }
    findJ = lo; findPre = IN;
}

static void addShop(int x, int t) {
    if (cnt[t] == 0) zeroTypes--;
    cnt[t]++;
    multiset<int>::iterator it = S[t].insert(x);
    ll p = (it == S[t].begin()) ? NINF : (ll)*prev(it);
    multiset<int>::iterator nx = next(it);
    ll s = (nx == S[t].end()) ? POS : (ll)*nx;
    delGap(p, s);
    addGap(p, (ll)x);
    addGap((ll)x, s);
}
static void delShop(int x, int t) {
    multiset<int>::iterator it = S[t].find(x);
    ll p = (it == S[t].begin()) ? NINF : (ll)*prev(it);
    multiset<int>::iterator nx = next(it);
    ll s = (nx == S[t].end()) ? POS : (ll)*nx;
    delGap(p, (ll)x);
    delGap((ll)x, s);
    addGap(p, s);
    S[t].erase(it);
    cnt[t]--;
    if (cnt[t] == 0) zeroTypes++;
}

int main() {
    if (scanf("%d %d %d", &n, &K, &qn) != 3) return 0;
    shop_.resize(n);
    vector<int> xs; xs.reserve(n + 1);
    for (int i = 0; i < n; i++) {
        int x, t, a, b;
        scanf("%d %d %d %d", &x, &t, &a, &b);
        shop_[i].x = x; shop_[i].t = t - 1; shop_[i].a = a; shop_[i].b = b;
        xs.push_back(x);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    us.reserve(xs.size() + 1); us.push_back(-1);      // 0 号表示 NINF
    for (size_t i = 0; i < xs.size(); i++) us.push_back(xs[i]);
    m = (int)us.size();
    uval.resize(m);
    uval[0] = NINF;
    for (int i = 1; i < m; i++) uval[i] = (ll)us[i];
    // 后面补齐的叶子用 POS, 保证 u[j] 单调不减 (判定式 P[j]+u[j] 才有单调性)
    sz = 1; while (sz < m) sz <<= 1;
    uval.resize(sz, POS);
    seg.assign(sz * 2 + 2, NINF);
    gv.resize(m);

    // 初始: 每个类型只有一个 gap (-INF, +INF)
    cnt.assign(K, 0);
    S.resize(K);
    zeroTypes = K;
    for (int t = 0; t < K; t++) addGap(NINF, POS);

    byA.resize(n); byB.resize(n);
    for (int i = 0; i < n; i++) byA[i] = byB[i] = i;
    const vector<Shop>& S_ = shop_;
    sort(byA.begin(), byA.end(), [&](int i, int j) { return S_[i].a < S_[j].a; });
    sort(byB.begin(), byB.end(), [&](int i, int j) { return S_[i].b < S_[j].b; });

    vector<int> qidx(qn);
    vector<int> ql(qn), qy(qn);
    for (int i = 0; i < qn; i++) { scanf("%d %d", &ql[i], &qy[i]); qidx[i] = i; }
    sort(qidx.begin(), qidx.end(), [&](int i, int j) { return qy[i] < qy[j]; });

    vector<ll> ans(qn);
    int pa = 0, pb = 0;
    for (int qi = 0; qi < qn; qi++) {
        int qi2 = qidx[qi], y = qy[qi2];
        while (pa < n && S_[byA[pa]].a <= y) { addShop(S_[byA[pa]].x, S_[byA[pa]].t); pa++; }
        while (pb < n && S_[byB[pb]].b < y) { delShop(S_[byB[pb]].x, S_[byB[pb]].t); pb++; }
        if (zeroTypes > 0) { ans[qi2] = -1; continue; }
        ll l = ql[qi2], target = 2 * l;
        descend(1, 0, sz - 1, NINF, target);
        ll Tmin = uval[findJ] < (target - findPre) ? uval[findJ] : (target - findPre);
        ll r = l - Tmin;
        if (r < 0) r = 0;
        ans[qi2] = r;
    }
    // 逐行输出, 与官方样例 .ans 字节格式一致
    string out;
    out.reserve((size_t)qn * 10);
    char buf[24];
    for (int i = 0; i < qn; i++) {
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans[i]);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
