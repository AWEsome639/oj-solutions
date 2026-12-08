// ============================================================================
//  ⛔ 已证伪，禁止提交 (DISPROVEN — DO NOT SUBMIT)
//
//  本文件保留的是「最接近的一次尝试」，在随机小规模对拍中**两个方向都错**：
//    seed151: 前缀 6 输出 5，真值 4（多报）
//    seed132: 前缀 5 输出 1，真值 2（少报）
//    seed182: 前缀 7 输出 2，真值 5（少报）
//  反例与诊断见 uoj-730.md 第 5 节。它通过了 UOJ 附件的全部 4 组官方样例，
//  但这 4 组的分辨力对这处 bug 为 0。
//
//  错误根因：为了把「蚂蚁 ⇒ u 在 [X-L, X+L] 上整体减 w」做成可打 tag 的区间加，
//  本代码假设「跨度 ≤ 2L 的节点内最优解至多含一个关」，并用 g[4]（恰一个关）承载。
//  该假设不成立：合并两个区间会把「开」点移到节点外，v_l 不再属于本节点，
//  故 per-node 的「至多一关」无法由全局合并论证推出。
// ============================================================================
// UOJ #730 【JOISC2022】蚂蚁与方糖 (JOI 2022 Day3 Ants and Sugar)
// 传统题：标准输入输出，无交互。
//
// 模型：蚂蚁与方糖的二分图最大匹配（|p-q|<=L 连边）。
// Hall 定理：最大匹配 = 方糖总数 - max_{S⊆方糖} (|S| - |N(S)|)。
// 取 S = 若干互不相交的坐标区间 [l_i, r_i] 的并（终点取在方糖坐标上），
//   |S|-|N(S)| = Σ ( 方糖[l_i,r_i] - 蚂蚁[l_i-L, r_i+L] )。
// 设 A(i)=方糖前缀, B(i)=蚂蚁前缀，则
//   u_i = A(i) - B(i+L),  v_i = B(i-L-1) - A(i-1),
// 单区间贡献 = u_r + v_l。
// 于是问题 = 从左到右选择若干 "开(取 v_l) / 关(取 u_r)" 交替的区间，最大权和。
// 用 2x2 max-plus 矩阵的线段树做动态 DP：
//   f[a][b] = 进入状态 a、离开状态 b 的最大权（0=区间外，1=区间内）。
// 单点(块)矩阵 = [[max(0,u+v), v], [-inf, 0]]；合并 = max-plus 乘法。
// 每次加点：蚂蚁在 X 处等价于 u 的 [X-L, X+L] 段减 w 与 [X+L+1,∞) 段 (u-=w,v+=w)；
//           方糖在 X 处等价于 u 的单点 X 加 w 与 [X+1,∞) 段 (u+=w,v-=w)。
// 后缀的 (u+=d,v-=d) 对固定 (a,b) 的状态是固定偏移，可直接打 tag。
// 只剩 u 加 d 的段 [X-L, X+L]（实跨度 <=2L）：该段内最优解至多含一个"关"，
// 故再维护 g[a][b] = 恰含一个"关"的最大权，u 加 d 只改 g。
// 复杂度 O(Q log Q)。
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);

struct Node {
    ll f[4];  // 无限制（0..3 对应 a*2+b）
    ll g[4];  // 恰好一个 "关"
    ll om;    // 不含 "关" 时 out->in 的最优值（即 max v）
    ll tA;    // 后缀 (u+=d, v-=d) 的懒标记
    ll tU;    // 仅 u+=d 的懒标记（只用于实跨度 <=2L 的节点）
};

static int S;                 // 叶子数（2 的幂）
static vector<Node> tr;
static vector<char> smallN;   // 实跨度 <= 2L
static vector<ll> keyv;       // 每个块左端点的坐标
static int m;                 // 块数
static ll LIM;                // 2L

static inline void mxupd(ll &a, ll b) { if (b > a) a = b; }
static inline ll addv(ll a, ll b) {
    if (a <= NEG / 2 || b <= NEG / 2) return NEG;
    return a + b;
}

static inline void applyA(int p, ll d) {
    Node &t = tr[p];
    if (t.f[1] > NEG / 2) t.f[1] -= d;
    if (t.f[2] > NEG / 2) t.f[2] += d;
    if (t.g[1] > NEG / 2) t.g[1] -= d;
    if (t.g[2] > NEG / 2) t.g[2] += d;
    if (t.om > NEG / 2) t.om -= d;
    t.tA += d;
}

// u += d（只对 small 节点调用；g 全部平移，f 由 f0 与 g 重算）
static inline void applyU(int p, ll d) {
    Node &t = tr[p];
    for (int k = 0; k < 4; ++k)
        if (t.g[k] > NEG / 2) t.g[k] += d;
    t.tU += d;
    t.f[0] = max(0LL, t.g[0]);
    t.f[1] = max(t.om, t.g[1]);
    t.f[2] = max(NEG, t.g[2]);
    t.f[3] = max(0LL, t.g[3]);
}

static inline void push(int p) {
    if (tr[p].tA != 0) {
        applyA(p << 1, tr[p].tA);
        applyA(p << 1 | 1, tr[p].tA);
        tr[p].tA = 0;
    }
    if (tr[p].tU != 0) {
        applyU(p << 1, tr[p].tU);
        applyU(p << 1 | 1, tr[p].tU);
        tr[p].tU = 0;
    }
}

static inline void pull(int p) {
    const Node &A = tr[p << 1], &B = tr[p << 1 | 1];
    Node &C = tr[p];
    // f = fA (x) fB   (max,+)
    ll t;
    t = addv(A.f[0], B.f[0]); mxupd(t, addv(A.f[1], B.f[2])); C.f[0] = t;
    t = addv(A.f[0], B.f[1]); mxupd(t, addv(A.f[1], B.f[3])); C.f[1] = t;
    t = addv(A.f[2], B.f[0]); mxupd(t, addv(A.f[3], B.f[2])); C.f[2] = t;
    t = addv(A.f[2], B.f[1]); mxupd(t, addv(A.f[3], B.f[3])); C.f[3] = t;
    C.om = max(A.om, B.om);
    if (smallN[p]) {
        // g = max( f0A (x) gB , gA (x) f0B )，f0 = [[0,om],[NEG,0]] 稀疏
        ll g00 = max(B.g[0], addv(A.om, B.g[2]));
        g00 = max(g00, A.g[0]);
        ll g01 = addv(B.g[1], 0); mxupd(g01, addv(A.om, B.g[3]));
        mxupd(g01, addv(A.g[0], B.om)); mxupd(g01, A.g[1]);
        ll g10 = max(A.g[2], B.g[2]);
        ll g11 = max(B.g[3], addv(A.g[2], B.om));
        mxupd(g11, A.g[3]);
        C.g[0] = g00; C.g[1] = g01; C.g[2] = g10; C.g[3] = g11;
        C.f[0] = max(0LL, g00);
        C.f[1] = max(C.om, g01);
        C.f[2] = max(NEG, g10);
        C.f[3] = max(0LL, g11);
    }
}

// 后缀区间 [ql, qr) 的 (u+=d, v-=d)
static void updA(int p, int l, int r, int ql, int qr, ll d) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) { applyA(p, d); return; }
    push(p);
    int mid = (l + r) >> 1;
    updA(p << 1, l, mid, ql, qr, d);
    updA(p << 1 | 1, mid, r, ql, qr, d);
    pull(p);
}

// 区间 [ql, qr) 的 u+=d（保证被覆盖的规范节点实跨度 <= 2L）
static void updU(int p, int l, int r, int ql, int qr, ll d) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) { applyU(p, d); return; }
    push(p);
    int mid = (l + r) >> 1;
    updU(p << 1, l, mid, ql, qr, d);
    updU(p << 1 | 1, mid, r, ql, qr, d);
    pull(p);
}

static void build(int p, int l, int r) {
    if (r - l == 1) {
        ll om, f0[4], g[4];
        if (l < m) { om = 0; f0[0] = 0; f0[1] = 0; f0[2] = NEG; f0[3] = 0;
                     g[0] = 0; g[1] = NEG; g[2] = 0; g[3] = NEG; }
        else       { om = NEG; f0[0] = 0; f0[1] = NEG; f0[2] = NEG; f0[3] = 0;
                     g[0] = NEG; g[1] = NEG; g[2] = NEG; g[3] = NEG; }
        tr[p].om = om;
        tr[p].tA = tr[p].tU = 0;
        for (int k = 0; k < 4; ++k) {
            tr[p].g[k] = g[k];
            tr[p].f[k] = max(f0[k], g[k]);
        }
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid, r);
    int rr = min(r, m - 1);
    int ll_ = min(l, m - 1);
    smallN[p] = (keyv[rr] - keyv[ll_] <= LIM) ? 1 : 0;
    pull(p);
}

int main() {
    int Q;
    ll L;
    if (scanf("%d %lld", &Q, &L) != 2) return 1;
    LIM = 2 * L;
    vector<int> T(Q);
    vector<ll> X(Q), AA(Q);
    vector<ll> keys;
    keys.reserve(2 * Q);
    for (int i = 0; i < Q; ++i) {
        scanf("%d %lld %lld", &T[i], &X[i], &AA[i]);
        if (T[i] == 1) { keys.push_back(X[i] - L); keys.push_back(X[i] + L + 1); }
        else           { keys.push_back(X[i]);      keys.push_back(X[i] + 1); }
    }
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    keyv.swap(keys);
    m = (int)keyv.size();

    S = 1;
    while (S < m) S <<= 1;
    tr.assign((size_t)2 * S, Node());
    smallN.assign((size_t)2 * S, 0);
    // 先把所有节点当 small 建，建完再按真实跨度修正
    for (int p = 1; p < 2 * S; ++p) smallN[p] = 1;
    build(1, 0, S);

    ll totalSugar = 0;
    for (int i = 0; i < Q; ++i) {
        ll x = X[i], w = AA[i];
        if (T[i] == 1) {
            int lo = (int)(lower_bound(keyv.begin(), keyv.end(), x - L) - keyv.begin());
            int hi = (int)(upper_bound(keyv.begin(), keyv.end(), x + L) - keyv.begin());
            if (lo < hi) updU(1, 0, S, lo, hi, -w);
            int s = (int)(lower_bound(keyv.begin(), keyv.end(), x + L + 1) - keyv.begin());
            if (s < m) updA(1, 0, S, s, m, -w);
        } else {
            int id = (int)(lower_bound(keyv.begin(), keyv.end(), x) - keyv.begin());
            updU(1, 0, S, id, id + 1, w);
            int s = (int)(lower_bound(keyv.begin(), keyv.end(), x + 1) - keyv.begin());
            if (s < m) updA(1, 0, S, s, m, w);
            totalSugar += w;
        }
        printf("%lld\n", totalSugar - tr[1].f[0]);
    }
    return 0;
}
