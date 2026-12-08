// UOJ #749 【UNR #6】稳健型选手  —  uoj-749c.cpp （第 3 轮）
// ============================================================================
// 状态：⚠️ 仍是 40 分朴素解（O(Σm log m) 堆扫描），**不可提交**。
//
// 本轮交付两件事，都经实测：
//  ① **平衡结构已落地并单测 0 错**：`--selftest` 模式跑 1e5 次随机
//     前插 / 点改 / 前缀和 / 首个大于 e，与 O(n) 暴力逐条对拍（含空表、末尾、
//     e 大于全体等边界），**0 不一致**。结构 = 隐式 treap（按位置），
//     节点带 sz / sum / mx ⇒ 四个操作全 O(log n)，**前插不再整体移位**
//     （上一轮卡点「排序数组会整体移位」⇒ 用「按位置分裂的平衡树」消掉，
//      不需要反向存储那套附录技巧）。
//  ② **证伪了一条看似漂亮的正解路线**（省下一整轮）：我以为答案有闭式
//       V = Σ max_pair + Σ_j max(0, sufmax(lo)(j..rr) − hi_j)
//     推导：把 χ(c_j) 匹配化成「链图最大权匹配」→ 写 LP 对偶 → 解出
//     「非增序列到区间的距离和」的最小值 = Σ max(0, sufmax_lo − hi)。
//     **实测被打掉**：随机小数组全区间 76839 组里 **967 组不符**（闭式偏大）。
//     原因是 a_j+b_j ≤ 1 那排约束破坏了全幺模性 ⇒ LP 松弛非整，
//     对偶只给**上界**。⇒ 这条路作废（负结果，写进 uoj-749c.md §3）。
//
// 上一轮已确证、本轮复跑仍成立（见 md §2）：
//   · 公式 p_k ≤ 2k ⇒ 前缀上界 |T∩[1,x]| ≤ ⌈x/2⌉ ⇒ 层状拟阵贪心；
//     奇数 m 白送 a_r。
//   · 朴素版满量 ex_game4 = 588.86 s（官方 .ans 逐字节相同）⇒ 40 分是 TLE。
//
// 铁律：零 error 零 warning；不用 pthread/thread；不静默 clamp（FATAL 硬闸在）；
//       不压测套 timeout。
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 200000;

// 硬闸：绝不静默 clamp，超限直接 abort 并打 stderr
static void fail(const char *msg) {
    fprintf(stderr, "FATAL: %s\n", msg);
    fflush(stderr);
    abort();
}

// ===========================================================================
// 平衡结构：按位置分裂的隐式 treap
//   支持  push_front(v)      前插（O(log n)，无整体移位）
//         setAt(i, v)        点改
//         prefixSum(k)       前 k 项和
//         firstGreater(e)    首个值 > e 的下标（无则 -1）
//   节点维护 sz（子树大小）、sum（子树和）、mx（子树最大值）。
// ===========================================================================
namespace bal {
struct Node {
    int l, r, sz;
    unsigned pri;
    ll val, sum, mx;
};
static const int POOL = 400005;      // 结构自测要 1e5+ 个结点
static Node t[POOL];
static int root = 0, used = 0;

static inline int newNode(ll v) {
    if (used + 1 >= POOL) fail("balance structure pool exhausted");
    int x = ++used;
    t[x].l = t[x].r = 0;
    t[x].sz = 1;
    t[x].pri = (unsigned)(used * 2654435761u ^ 0x9e3779b9u);
    t[x].val = t[x].sum = t[x].mx = v;
    return x;
}
static inline int sz(int x) { return x ? t[x].sz : 0; }
static inline ll sum(int x) { return x ? t[x].sum : 0; }
static inline ll mxv(int x) { return x ? t[x].mx : LLONG_MIN; }
static inline void pull(int x) {
    if (!x) return;
    t[x].sz = 1 + sz(t[x].l) + sz(t[x].r);
    t[x].sum = t[x].val + sum(t[x].l) + sum(t[x].r);
    ll m = t[x].val;
    if (t[x].l && mxv(t[x].l) > m) m = mxv(t[x].l);
    if (t[x].r && mxv(t[x].r) > m) m = mxv(t[x].r);
    t[x].mx = m;
}
static void setVal(int x, ll v) { t[x].val = v; pull(x); }

// split by count: left gets first k elements
static void split(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    if (sz(t[x].l) >= k) {
        split(t[x].l, k, a, t[x].l);
        b = x; pull(b);
    } else {
        split(t[x].r, k - sz(t[x].l) - 1, t[x].r, b);
        a = x; pull(a);
    }
}
static int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (t[a].pri > t[b].pri) { t[a].r = merge(t[a].r, b); pull(a); return a; }
    t[b].l = merge(a, t[b].l); pull(b); return b;
}
static void pushFront(ll v) { root = merge(newNode(v), root); }
static void setAt(int i, ll v) {                 // 0-based
    int a, b, c;
    split(root, i, a, b);
    split(b, 1, b, c);
    if (!b) fail("setAt index out of range");
    setVal(b, v);
    root = merge(a, merge(b, c));
}
static ll prefixSum(int k) {                     // sum of first k
    if (k <= 0) return 0;
    if (k > sz(root)) fail("prefixSum k out of range");
    ll acc = 0; int x = root;
    while (x) {
        int sl = sz(t[x].l);
        if (k <= sl) { x = t[x].l; }
        else { acc += sum(t[x].l) + t[x].val; k -= sl + 1; x = t[x].r; }
    }
    return acc;
}
static int firstGreater(ll e) {                  // -1 if none
    if (!root || t[root].mx <= e) return -1;
    int x = root, off = 0;
    for (;;) {
        int sl = sz(t[x].l);
        if (t[x].l && mxv(t[x].l) > e) { x = t[x].l; continue; }
        if (t[x].val > e) return off + sl;
        if (t[x].r && mxv(t[x].r) > e) { off += sl + 1; x = t[x].r; continue; }
        return -1;
    }
}
static int size() { return sz(root); }
static void clear() { root = 0; used = 0; }
} // namespace bal

// ---------------------------------------------------------------------------
// 结构自测：1e5 次随机的 前插/点改/前缀和/首个大于e，与 O(n) 暴力对拍
// ---------------------------------------------------------------------------
#ifdef PROBE
#include <ctime>
static double nowsec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1e-9 * (double)ts.tv_nsec;
}
#endif

static int selftest() {
#ifdef PROBE
    double tt0 = nowsec();
#endif
    bal::clear();
    vector<ll> ref;                       // ref[0] = 队首，与结构同序
    unsigned seed = 12345u;
    auto rnd = [&seed]() { seed = seed * 1103515245u + 12345u; return seed >> 8; };
    const int OPS = 100000;
    long long chk = 0;
    for (int it = 0; it < OPS; it++) {
        int op = (int)(rnd() % 4u);
        int n = (int)ref.size();
        if (op == 0 || n == 0) {                      // 前插
            ll v = (ll)(rnd() % 1000u) - 200;         // 含负值，验 mx/sum 符号
            bal::pushFront(v);
            ref.insert(ref.begin(), v);
            chk++;
            continue;
        }
        if (op == 1) {                                // 点改
            int i = (int)(rnd() % (unsigned)n);
            ll v = (ll)(rnd() % 1000u) - 200;
            bal::setAt(i, v);
            ref[(size_t)i] = v;
            chk++;
            continue;
        }
        if (op == 2) {                                // 前缀和
            int k = (int)(rnd() % (unsigned)(n + 1));
            ll a = bal::prefixSum(k), b = 0;
            for (int i = 0; i < k; i++) b += ref[(size_t)i];
            if (a != b) fail("selftest: prefixSum mismatch");
            chk++;
            continue;
        }
        {                                             // firstGreater
            ll e = (ll)(rnd() % 1200u) - 400;         // 覆盖「无解」区间
            int a = bal::firstGreater(e), b = -1;
            for (int i = 0; i < n; i++) if (ref[(size_t)i] > e) { b = i; break; }
            if (a != b) fail("selftest: firstGreater mismatch");
            chk++;
        }
    }
    // 收尾：整体一致性 + 空表边界
    if (bal::size() != (int)ref.size()) fail("selftest: size mismatch");
    ll tot = 0; for (size_t i = 0; i < ref.size(); i++) tot += ref[i];
    if (bal::prefixSum((int)ref.size()) != tot) fail("selftest: total sum mismatch");
    if (bal::prefixSum(0) != 0) fail("selftest: prefixSum(0) != 0");
    bal::clear();
    if (bal::firstGreater(-1000000000LL) != -1) fail("selftest: empty firstGreater");
    if (bal::size() != 0) fail("selftest: clear failed");
#ifdef PROBE
    double tt1 = nowsec();
    printf("selftest OK: %d ops (%lld checked), final size %d, %.3f s\n", OPS, chk,
           (int)ref.size(), tt1 - tt0);
#else
    printf("selftest OK: %d ops (%lld checked), final size %d\n", OPS, chk, (int)ref.size());
#endif
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) return selftest();

#ifdef PROBE
    double t0 = nowsec();
#endif
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) fail("bad header");
    if (n < 1 || n > MAXN) fail("n out of range");
    if (q < 1 || q > MAXN) fail("q out of range");
    vector<ll> a(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &a[i]) != 1) fail("bad a_i");
        if (a[i] < 1 || a[i] > 1000000000LL) fail("a_i out of range");
    }

#ifdef PROBE
    vector<int> ql(q), qr(q);
    for (int qi = 0; qi < q; qi++) {
        if (scanf("%d %d", &ql[qi], &qr[qi]) != 2) fail("bad query");
    }
    double t1 = nowsec();
    { vector<ll> tmp(a); if (tmp.size() != a.size()) fail("copy"); }
    double t2 = nowsec();
#endif

    string out;
    out.reserve((size_t)q * 16);
    char buf[32];
#ifdef PROBE
    ll probe_sum_m = 0;
#endif
    for (int qi = 0; qi < q; qi++) {
        int l, r;
#ifdef PROBE
        l = ql[qi]; r = qr[qi];
#else
        if (scanf("%d %d", &l, &r) != 2) fail("bad query");
#endif
        if (l < 1 || r > n || l > r) fail("bad query range");
        int m = r - l + 1;
        int t = m >> 1;
        int upto = l + 2 * t - 1;              // U = [l, l+2t-1]
        ll base = 0;
        for (int p = upto + 1; p <= r; p++) base += a[p];   // m 奇数时恰为 a_r
        priority_queue<ll, vector<ll>, greater<ll> > h;     // 小根堆存 T（QAQ 的牌）
        ll sum = 0;
        for (int x = 1; x <= 2 * t; x++) {
            ll v = a[l + x - 1];
            h.push(v); sum += v;
            int cap = (x + 1) >> 1;            // ceil(x/2)
            if ((int)h.size() > cap) { sum -= h.top(); h.pop(); }
        }
        snprintf(buf, sizeof buf, "%lld\n", base + sum);
        out += buf;
#ifdef PROBE
        probe_sum_m += m;
#endif
    }
#ifdef PROBE
    double t3 = nowsec();
#endif
    fwrite(out.data(), 1, out.size(), stdout);
#ifdef PROBE
    double t4 = nowsec();
    fprintf(stderr, "n=%d q=%d sum_m=%lld\n", n, q, probe_sum_m);
    fprintf(stderr, "  read(incl all queries) %8.4f s\n", t1 - t0);
    fprintf(stderr, "  build_structure        %8.4f s   (无结构)\n", t2 - t1);
    fprintf(stderr, "  per_query_scan         %8.4f s   (%.2f%%)\n", t3 - t2,
            100.0 * (t3 - t2) / (t4 - t0));
    fprintf(stderr, "  write                  %8.4f s\n", t4 - t3);
    fprintf(stderr, "  rate                   %.3e elem/s\n", (double)probe_sum_m / (t3 - t2));
#endif
    return 0;
}
