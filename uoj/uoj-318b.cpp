// UOJ #318 【NOI2017】蔬菜 —— 批量合并版
// 标准 IO（附件无 .h / grader.cpp）=> 必须有 main
//
// 【1. 上一版为什么在最坏档跑不完】
// 上一版时光倒流，第 t 天把 "当前可用" 的菜按单位取 m 个。退化点不在 pop 粒度
// （它已按 min(剩余, rem) 批量），而在 (菜 × 天) 这个乘积：
//   每天要把全部 pending 菜重入堆 + 取 m 个 → 每天 O(n + m) 次堆操作。
// 最坏档 n=1e5, m=1e5, x=1, c=1e5, P=1e5：入堆 4.0e10、取出 2.0e10，必 TLE。
//
// 【2. 新口径：按"价值档"做 Hall 计数，完全不碰天】
// 把每件货记成 (价值, 截止日)：第 i 种菜的首卖加成是 1 件
//   货（价值 a_i+s_i、截止日 K_i=ceil(c_i/x_i)，取该菜最灵活的那一件），
// 其余 c_i-1 件价值 a_i、按变质表：截止日 d 有 x_i 件(d<K_i)，末批
//   c_i-1-(K_i-1)x_i 件仍在 K_i（x_i=0 则全部截止日无穷）。
// 问题即 "货带截止日，每天 m 个槽，最大化价值和"，是 transversal matroid
// 上的贪心 ⇒ 按价值降序做极大延拓，于是
//   F(S) = S 里能排下的最多件数 = min_{d=0..P} [ m*d + #(S 里截止日 > d) ]
// （嵌套邻域二部图 b-匹配的 König 型闭式：对任意 d，截止日 ≤ d 的货只能挤进
//  前 d 天的 m*d 个槽；d=P 一项就是总容量 m*P，故须把截止日截到 P）。
// 于是"价值恰为 v 的那一档卖出多少件" = F(价值>=v) - F(价值>v)，逐档累加就得到
// 卖掉的价值多重集；再由同一族 matroid 的截断性质：
//   卖 p 天的最优 = 多重集里价值最大的 m*p 件（因 d>=p 的项都 >= m*p）
// ⇒ 降序前缀和 + 二分即可回答全部询问。
//
// 【3. 单档 F 的计算（这是"批量合并"的核心）】
// 记 Y[d] = 截止日恰为 d 的件数、C(d)=Y[1..d]、T=总件数，则
//   G(d) := m*d + T - C(d) = m*d + #(截止日 > d)， F = min_{d=0..P} G(d)，
// 而 d=P 处 G=m*P，所以只需算 min_{d<=P-1} W(d)，W(d) := m*d - C(d)：
//       F = min( m*P , T + min_{d<=P-1} W(d) )
// 插一件货只改 C 的两段：前缀斜率段 [0,K-1] 加 x_i*d、后缀 [K,P-1] 加定值
// （首卖加成是后缀 +1）。所以 W 上只有两种更新：
//   ① 前缀仿射加 (a*d+b)   ② 区间定值加
// 就这两类，用"分块 + 每块下凸包 + 单调指针"做：每块存 base[d] 与懒标记
// (A,B)（真实值 = base[d]+A*d+B），块内维护 (d,base[d]) 的下凸包；仿射更新
// 只把 A 往负方向推，故块内最优点沿凸包单调右移（均摊 O(1)），定值更新只
// 平移块的 min。块边界处物化 + 重建凸包 O(B)。全过程与 m 无关。
//
// 【4. 复杂度】O((n+k) log(n+P) + n*(P/B + B))，取 B=128 → 约 1~2e8 次简单运算；
//   空间 O(n + P)。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <utility>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 100005;

static int n, k;
static ll m;
static ll a[MAXN], s[MAXN], c[MAXN], x[MAXN];
static ll Ktrue[MAXN];   // ceil(c_i/x_i)；x_i=0 记 INF
static ll posL[MAXN];    // 末批截止日 min(K_i, P)
static ll Lpre[MAXN];    // 斜率段右端 min(K_i-1, P-1)

static char *ibuf;
static size_t ipos, isize;

static void initIO(void) {
    ibuf = (char *)malloc(1 << 26);
    isize = fread(ibuf, 1, 1 << 26, stdin);
    ipos = 0;
}

static ll readInt(void) {
    while (ipos < isize && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    if (ipos >= isize) return 0;
    int neg = 0;
    if (ibuf[ipos] == '-') { neg = 1; ipos++; }
    ll v = 0;
    while (ipos < isize && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        v = v * 10 + (ll)(ibuf[ipos] - '0');
        ipos++;
    }
    return neg ? -v : v;
}

// ── 分块结构：维护 W[d] (d=0..N-1)，支持前缀仿射加 / 区间定值加 / 全局最小 ──
static int N = 0, Bsz = 0, nb = 0;
static std::vector<ll> base_;
static std::vector<ll> blkA, blkB, blkMin;
static std::vector<std::vector<int> > hull;
static std::vector<int> hpos;

static inline int blkLo(int b) { return b * Bsz; }
static inline int blkHi(int b) { return std::min(N - 1, b * Bsz + Bsz - 1); }

static inline void advanceBlk(int b) {
    const std::vector<int> &h = hull[(size_t)b];
    ll A = blkA[(size_t)b];
    int &p = hpos[(size_t)b];
    size_t sz = h.size();
    while ((size_t)p + 1 < sz) {
        int d0 = h[(size_t)p], d1 = h[(size_t)p + 1];
        ll v0 = base_[(size_t)d0] + A * (ll)d0;
        ll v1 = base_[(size_t)d1] + A * (ll)d1;
        if (v1 <= v0) p++; else break;
    }
    int dd = h[(size_t)p];
    blkMin[(size_t)b] = blkB[(size_t)b] + base_[(size_t)dd] + A * (ll)dd;
}

static void rebuildBlk(int b) {
    std::vector<int> &h = hull[(size_t)b];
    h.clear();
    int lo = blkLo(b), hi = blkHi(b);
    for (int d = lo; d <= hi; d++) {
        while (h.size() >= 2) {
            int p1 = h[h.size() - 2], p2 = h[h.size() - 1];
            // 下凸包判定：(v2-v1)/(p2-p1) >= (v3-v2)/(p3-p2) 则弹出 p2
            ll lhs = (base_[(size_t)p2] - base_[(size_t)p1]) * (ll)(d - p2);
            ll rhs = (base_[(size_t)d] - base_[(size_t)p2]) * (ll)(p2 - p1);
            if (lhs >= rhs) h.pop_back(); else break;
        }
        h.push_back(d);
    }
    hpos[(size_t)b] = 0;
    advanceBlk(b);
}

static void pushBlk(int b) {
    ll A = blkA[(size_t)b], B = blkB[(size_t)b];
    if (A == 0 && B == 0) return;
    int lo = blkLo(b), hi = blkHi(b);
    for (int d = lo; d <= hi; d++) base_[(size_t)d] += A * (ll)d + B;
    blkA[(size_t)b] = 0;
    blkB[(size_t)b] = 0;
}

// W[d] += A*d + B, d ∈ [l, r]
static void rangeAffine(int l, int r, ll A, ll Bv) {
    if (l > r) return;
    if (l < 0) l = 0;
    if (r > N - 1) r = N - 1;
    if (l > r) return;
    int b1 = l / Bsz, b2 = r / Bsz;
    if (b1 == b2) {
        pushBlk(b1);
        for (int d = l; d <= r; d++) base_[(size_t)d] += A * (ll)d + Bv;
        rebuildBlk(b1);
        return;
    }
    pushBlk(b1);
    for (int d = l; d <= blkHi(b1); d++) base_[(size_t)d] += A * (ll)d + Bv;
    rebuildBlk(b1);
    if (A == 0) {
        for (int b = b1 + 1; b < b2; b++) { blkB[(size_t)b] += Bv; blkMin[(size_t)b] += Bv; }
    } else {
        for (int b = b1 + 1; b < b2; b++) { blkA[(size_t)b] += A; blkB[(size_t)b] += Bv; advanceBlk(b); }
    }
    pushBlk(b2);
    for (int d = blkLo(b2); d <= r; d++) base_[(size_t)d] += A * (ll)d + Bv;
    rebuildBlk(b2);
}

static ll globalMin(void) {
    ll best = blkMin[0];
    for (int b = 1; b < nb; b++) if (blkMin[(size_t)b] < best) best = blkMin[(size_t)b];
    return best;
}

static void stInit(int npos) {
    N = npos;
    if (N <= 0) return;
    Bsz = 128;
    nb = (N + Bsz - 1) / Bsz;
    base_.assign((size_t)N, 0);
    blkA.assign((size_t)nb, 0);
    blkB.assign((size_t)nb, 0);
    blkMin.assign((size_t)nb, 0);
    hull.assign((size_t)nb, std::vector<int>());
    hpos.assign((size_t)nb, 0);
    for (int d = 0; d < N; d++) base_[(size_t)d] = m * (ll)d;   // W(d)=m*d（初始 C=0）
    for (int b = 0; b < nb; b++) rebuildBlk(b);
}

static ll totalItems = 0;   // T
static ll Fnow = 0;

static ll computeF(ll P) {
    ll inner = totalItems + globalMin();
    ll cap = m * P;
    return inner < cap ? inner : cap;
}

static void insertBonus(int i) {
    rangeAffine((int)posL[i], N - 1, 0, -1);   // C(d) += 1 for d >= K
    totalItems += 1;
}

static void insertRegular(int i) {
    ll cnt = c[i] - 1;
    if (cnt <= 0) return;
    if (x[i] > 0 && Lpre[i] >= 1) {
        rangeAffine(0, (int)Lpre[i], -x[i], 0);   // 斜率段 C(d) += x*d
    }
    rangeAffine((int)posL[i], N - 1, 0, -cnt);    // 平段 C(d) += cnt
    totalItems += cnt;
}

struct Ev {
    ll val;
    int kind;   // 0 = 首卖加成，1 = 普通件
    int idx;
    bool operator<(const Ev &o) const {
        if (val != o.val) return val > o.val;
        return kind < o.kind;
    }
};

static void printInt128(lll v) {
    if (v == 0) { putchar('0'); putchar('\n'); return; }
    char buf[64];
    int p = 0;
    while (v > 0) { buf[p++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (p > 0) putchar(buf[--p]);
    putchar('\n');
}

int main(void) {
    initIO();
    n = (int)readInt();
    m = readInt();
    k = (int)readInt();
    for (int i = 0; i < n; i++) {
        a[i] = readInt();
        s[i] = readInt();
        c[i] = readInt();
        x[i] = readInt();
    }
    std::vector<int> q((size_t)(k > 0 ? k : 1), 0);
    ll P = 0;
    for (int i = 0; i < k; i++) {
        q[(size_t)i] = (int)readInt();
        if ((ll)q[(size_t)i] > P) P = (ll)q[(size_t)i];
    }
    if (k == 0) return 0;
    if (P <= 0) {
        for (int i = 0; i < k; i++) { putchar('0'); putchar('\n'); }
        return 0;
    }

    const ll INF = (ll)4e18;
    for (int i = 0; i < n; i++) {
        if (c[i] <= 0 || x[i] == 0) Ktrue[i] = INF;
        else Ktrue[i] = (c[i] + x[i] - 1) / x[i];
        ll kk = Ktrue[i];
        posL[i] = (kk < P) ? kk : P;
        ll lp = kk - 1;
        if (lp > P - 1) lp = P - 1;
        if (lp < 0) lp = 0;
        Lpre[i] = lp;
    }

    stInit((int)P);   // d = 0..P-1

    std::vector<Ev> ev;
    ev.reserve((size_t)2 * (size_t)n);
    for (int i = 0; i < n; i++) {
        if (c[i] <= 0) continue;
        Ev e0; e0.val = a[i] + s[i]; e0.kind = 0; e0.idx = i;
        ev.push_back(e0);
        if (c[i] - 1 > 0) {
            Ev e1; e1.val = a[i]; e1.kind = 1; e1.idx = i;
            ev.push_back(e1);
        }
    }
    std::sort(ev.begin(), ev.end());

    std::vector<std::pair<ll, ll> > items;   // (价值, 件数)，价值降序
    items.reserve(ev.size());
    ll prevF = 0;
    size_t p = 0;
    while (p < ev.size()) {
        size_t q2 = p;
        while (q2 < ev.size() && ev[q2].val == ev[p].val) {
            if (ev[q2].kind == 0) insertBonus(ev[q2].idx);
            else insertRegular(ev[q2].idx);
            q2++;
        }
        Fnow = computeF(P);
        ll got = Fnow - prevF;
        if (got > 0) items.push_back(std::make_pair(ev[p].val, got));
        prevF = Fnow;
        p = q2;
    }

    int sz = (int)items.size();
    std::vector<ll> cntPre((size_t)sz + 1, 0);
    std::vector<lll> valPre((size_t)sz + 1, 0);
    for (int j = 0; j < sz; j++) {
        cntPre[(size_t)j + 1] = cntPre[(size_t)j] + items[(size_t)j].second;
        valPre[(size_t)j + 1] = valPre[(size_t)j] + (lll)items[(size_t)j].first * (lll)items[(size_t)j].second;
    }

    for (int qi = 0; qi < k; qi++) {
        lll X = (lll)m * (lll)q[(size_t)qi];
        if (X <= 0) { putchar('0'); putchar('\n'); continue; }
        if (X >= (lll)cntPre[(size_t)sz]) { printInt128(valPre[(size_t)sz]); continue; }
        int lo = 1, hi = sz;   // 第一个 cntPre[j] >= X
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if ((lll)cntPre[(size_t)mid] >= X) hi = mid; else lo = mid + 1;
        }
        lll ans = valPre[(size_t)lo - 1]
                + (X - (lll)cntPre[(size_t)lo - 1]) * (lll)items[(size_t)lo - 1].first;
        printInt128(ans);
    }
    return 0;
}
