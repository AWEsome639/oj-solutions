// UOJ #749 【UNR #6】稳健型选手  —  uoj-749d.cpp （第 4 轮）
// ============================================================================
// 第 4 轮唯一动作：把 treap 改成**可持久化**（路径复制），并单测
//   1000 个版本 × 每版 100 次操作 + 随机取版本回溯查询，与暴力对拍。
// 提交路径（主解）**一字未改**，仍是 O(Σm log m) 堆扫描 ⇒ 仍不可提交。
// ============================================================================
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
static const int POOL = 4000005;     // 可持久化：路径复制要 1e5 次操作 × O(log) 份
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

// ===========================================================================
// 【第 4 轮新增】可持久化层：路径复制（path copying）
//   规则：**只有新分配的结点才允许被修改**；旧版本的结点一律只读。
//   因此 pSplit / pMerge 递归路径上每个结点都先 clone，再在新结点上改指针；
//   未经过的子树直接共享（省内存，且因为永不写共享结点而安全）。
//   pSplit / pMerge 返回的每个非空根都是**本次新分配的**，可直接 setVal。
// ===========================================================================
static inline int cloneNode(int x) {
    if (used + 1 >= POOL) fail("balance pool exhausted (persistent clone)");
    int y = ++used;
    t[y] = t[x];                       // l,r,sz,pri,val,sum,mx 全拷
    return y;
}
static void pSplit(int x, int k, int &a, int &b) {   // 前 k 个给 a
    if (!x) { a = b = 0; return; }
    int y = cloneNode(x);
    if (sz(t[y].l) >= k) {
        pSplit(t[y].l, k, a, t[y].l);
        b = y;
    } else {
        pSplit(t[y].r, k - sz(t[y].l) - 1, t[y].r, b);
        a = y;
    }
    pull(y);
}
static int pMerge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (t[a].pri > t[b].pri) {
        int y = cloneNode(a);
        t[y].r = pMerge(t[y].r, b);
        pull(y);
        return y;
    }
    int y = cloneNode(b);
    t[y].l = pMerge(a, t[y].l);
    pull(y);
    return y;
}
static int pPushFront(int rt, ll v) { return pMerge(newNode(v), rt); }
static int pSetAt(int rt, int i, ll v) {            // 0-based，返回新根
    if (i < 0 || i >= sz(rt)) fail("pSetAt index out of range");
    int a, bc, c;
    pSplit(rt, i, a, bc);
    pSplit(bc, 1, bc, c);                           // bc 必是新结点 ⇒ 可原地改
    setVal(bc, v);
    return pMerge(a, pMerge(bc, c));
}
static ll prefixSumAt(int rt, int k) {              // 只读
    if (k < 0) fail("prefixSumAt negative");
    if (k > sz(rt)) fail("prefixSumAt k out of range");
    ll acc = 0; int x = rt;
    while (x) {
        int sl = sz(t[x].l);
        if (k <= sl) { x = t[x].l; }
        else { acc += sum(t[x].l) + t[x].val; k -= sl + 1; x = t[x].r; }
    }
    return acc;
}
static int firstGreaterAt(int rt, ll e) {           // 只读
    if (!rt || t[rt].mx <= e) return -1;
    int x = rt, off = 0;
    for (;;) {
        int sl = sz(t[x].l);
        if (t[x].l && mxv(t[x].l) > e) { x = t[x].l; continue; }
        if (t[x].val > e) return off + sl;
        if (t[x].r && mxv(t[x].r) > e) { off += sl + 1; x = t[x].r; continue; }
        return -1;
    }
}
// 遍历（只读，用于回溯全序列对拍）
static void walk(int x, std::vector<ll> &out) {
    if (!x) return;
    walk(t[x].l, out);
    out.push_back(t[x].val);
    walk(t[x].r, out);
}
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

// ===========================================================================
// 【第 4 轮】可持久化单测：1000 个版本 × 每版 100 次操作，随机取版本回溯查询
//   每个版本都从**某个更早版本**分叉出来（不是空树），所以旧版本必须仍然可查。
//   对拍：每版本的真实序列存一份 vector（暴力），回溯时用 walk() 全序列逐项比，
//   外加 size / 总和 / 随机 k 的前缀和 / 随机 e 的 firstGreater 四项。0 错才算过。
// ===========================================================================
struct PersistRef {
    std::vector<std::vector<ll> > seq;   // 每版本的真实序列
    std::vector<int> root;
};
static unsigned prnd_state = 987654321u;
static unsigned prnd() { prnd_state = prnd_state * 1103515245u + 12345u; return prnd_state >> 8; }

// 注意：这是**按位置**的隐式 treap，不是按值排序的 BST ⇒ 不查值有序，
// 只查三条聚合不变量 + 堆序：sz / sum / mx（增量结构最容易错的就是这三个）。
static void checkInvariants(int x, int &cnt, ll &tot) {
    if (!x) return;
    const bal::Node &nd = bal::t[x];
    if (nd.l && bal::t[nd.l].pri > nd.pri) fail("persist: heap order broken (left)");
    if (nd.r && bal::t[nd.r].pri > nd.pri) fail("persist: heap order broken (right)");
    checkInvariants(nd.l, cnt, tot);
    int sl = 0, sr = 0; ll su_ = 0, sur = 0;
    if (nd.l) { sl = bal::t[nd.l].sz; su_ = bal::t[nd.l].sum; }
    if (nd.r) { sr = bal::t[nd.r].sz; sur = bal::t[nd.r].sum; }
    if (nd.sz != 1 + sl + sr) fail("persist: sz invariant broken");
    if (nd.sum != nd.val + su_ + sur) fail("persist: sum invariant broken");
    ll m = nd.val;
    if (nd.l && bal::t[nd.l].mx > m) m = bal::t[nd.l].mx;
    if (nd.r && bal::t[nd.r].mx > m) m = bal::t[nd.r].mx;
    if (nd.mx != m) fail("persist: mx invariant broken");
    checkInvariants(nd.r, cnt, tot);
    cnt++;
    tot += nd.val;
}

static int selftest_persist() {
    bal::clear();
    const int VERS = 1000, OPS = 100;
    const size_t CAP = 1200;
    std::vector<std::vector<ll> > seq(VERS + 1);
    std::vector<int> root(VERS + 1, 0);
    int used_before = bal::used;
    long long checked = 0;
    for (int v = 1; v <= VERS; v++) {
        // 选分叉源：优先上一个版本；若太大就退回 [0, v-1] 里挑一个小的
        int src;
        if ((int)seq[v - 1].size() < (int)CAP) src = v - 1;
        else src = (int)(prnd() % (unsigned)v);
        if ((int)seq[src].size() >= (int)CAP) {
            src = 0;
            for (int u = v - 1; u >= 0 && u >= v - 40; u--)
                if ((int)seq[u].size() < (int)CAP) { src = u; break; }
        }
        seq[v] = seq[src];
        root[v] = root[src];
        for (int it = 0; it < OPS; it++) {
            int n = (int)seq[v].size();
            if (n == 0 || (n < (int)CAP && (prnd() % 100u) < 45u)) {
                ll val = (ll)(prnd() % 2000u) - 500;      // 含负值，验 mx/sum 符号
                root[v] = bal::pPushFront(root[v], val);
                seq[v].insert(seq[v].begin(), val);
                checked++;
                continue;
            }
            if ((prnd() % 100u) < 30u) {                  // 点改
                int i = (int)(prnd() % (unsigned)n);
                ll val = (ll)(prnd() % 2000u) - 500;
                root[v] = bal::pSetAt(root[v], i, val);
                seq[v][(size_t)i] = val;
                checked++;
                continue;
            }
            if ((prnd() % 100u) < 50u) {                  // 前缀和
                int k = (int)(prnd() % (unsigned)(n + 1));
                ll got = bal::prefixSumAt(root[v], k), want = 0;
                for (int i = 0; i < k; i++) want += seq[v][(size_t)i];
                if (got != want) fail("selftest_p: prefixSum mismatch");
                checked++;
                continue;
            }
            {                                             // firstGreater
                ll e = (ll)(prnd() % 2400u) - 800;
                int got = bal::firstGreaterAt(root[v], e), want = -1;
                for (int i = 0; i < n; i++) if (seq[v][(size_t)i] > e) { want = i; break; }
                if (got != want) fail("selftest_p: firstGreater mismatch");
                checked++;
            }
        }
    }
    // ---- 回溯：随机挑版本，全序列 + 四项 + 结构不变量 ----
    for (int t = 0; t < 300; t++) {
        int v = (int)(prnd() % (unsigned)(VERS + 1));
        std::vector<ll> got;
        bal::walk(root[v], got);
        if (got != seq[v]) fail("selftest_p: rollback sequence mismatch");
        int cnt = 0; ll tot = 0;
        checkInvariants(root[v], cnt, tot);
        if (cnt != (int)seq[v].size()) { fprintf(stderr, "DBG v=%d cnt=%d ref=%d szroot=%d walked=%d\n", v, cnt, (int)seq[v].size(), bal::sz(root[v]), (int)got.size()); fail("selftest_p: rollback size mismatch"); }
        ll want_tot = 0; for (size_t i = 0; i < seq[v].size(); i++) want_tot += seq[v][i];
        if (tot != want_tot) fail("selftest_p: rollback sum mismatch");
        if (bal::prefixSumAt(root[v], (int)seq[v].size()) != want_tot) fail("selftest_p: rollback total prefixSum");
        int k = (int)(prnd() % (unsigned)(seq[v].size() + 1));
        ll pw = 0; for (int i = 0; i < k; i++) pw += seq[v][(size_t)i];
        if (bal::prefixSumAt(root[v], k) != pw) fail("selftest_p: rollback prefixSum(k)");
        ll e = (ll)(prnd() % 2400u) - 800;
        int fg = -1;
        for (size_t i = 0; i < seq[v].size(); i++) if (seq[v][i] > e) { fg = (int)i; break; }
        if (bal::firstGreaterAt(root[v], e) != fg) fail("selftest_p: rollback firstGreater");
        checked += 6;
    }
    printf("selftest_p OK: %d versions x %d ops (%lld checks), nodes %d, maxlen %d\n",
           VERS, OPS, checked, bal::used - used_before,
           (int)seq[VERS].size());
    return 0;
}

// ===========================================================================
// 【第 5 轮】区间可合并摘要：三个定义 + 合成公式的自检
//   定义（段 A=(b_1..b_p)，shift c ≥ 0）：
//     capA        = p/2                                    （要求 p 偶！见下）
//     H_A(c,j)    = max{ Σ_{i∈T} b_i : |T|=j, ∀x: |T∩[1,x]| ≤ ⌈x/2⌉+c }
//     F_A(c)      = max_j H_A(c,j)
//   合成（|A| 偶, t=capA, B 长度任意）：
//     F_{A·B}(c)  = max_{0 ≤ j ≤ min(p, t+c)} [ H_A(c,j) + F_B(c + t − j) ]
//   关键：p 偶时 ⌈(p+y)/2⌉ = p/2 + ⌈y/2⌉ ⇒ B 只看到 c' = c+t−j，与 A 内部细节无关。
//   p 奇时此式**不成立**（多出 [y 偶] 的阶梯项）⇒ 段树必须保证"左侧永远偶长"。
// ===========================================================================
static inline ll capOf(int x, int c) { return (ll)((x + 1) / 2 + c); }

// 子集穷举真值器（p ≤ 20）
static ll bruteF(const vector<ll> &b, int c) {
    int p = (int)b.size();
    ll best = 0;                                   // 空集恒可行（c ≥ 0）
    for (int mask = 0; mask < (1 << p); mask++) {
        int cnt = 0; ll w = 0; bool ok = true;
        for (int x = 0; x < p; x++)
            if ((mask >> x) & 1) {
                cnt++; w += b[(size_t)x];
                if ((ll)cnt > capOf(x + 1, c)) { ok = false; break; }
            }
        if (ok && w > best) best = w;
    }
    return best;
}
static void bruteH(const vector<ll> &b, int c, vector<ll> &out) {   // out[j]
    int p = (int)b.size();
    out.assign((size_t)p + 1, LLONG_MIN / 4);
    for (int mask = 0; mask < (1 << p); mask++) {
        int cnt = 0; ll w = 0; bool ok = true;
        for (int x = 0; x < p; x++)
            if ((mask >> x) & 1) {
                cnt++; w += b[(size_t)x];
                if ((ll)cnt > capOf(x + 1, c)) { ok = false; break; }
            }
        if (!ok) continue;
        if (w > out[(size_t)cnt]) out[(size_t)cnt] = w;
    }
}

static int verify_compose() {
    const int CMAX = 4;                            // c ∈ [0,4]
    srand(20261130);
    long long checks = 0, bad = 0, concbad = 0;
    // ---- (a) 题目给的反例 ----
    {
        vector<ll> A, B;
        A.push_back(50); A.push_back(1);
        B.push_back(100); B.push_back(99); B.push_back(1); B.push_back(1);
        vector<ll> AB(A); AB.insert(AB.end(), B.begin(), B.end());
        ll fA0 = bruteF(A, 0), fA1 = bruteF(A, 1);
        ll fB0 = bruteF(B, 0), fB1 = bruteF(B, 1), fB2 = bruteF(B, 2);
        ll naive = fA0 + fB0, truth = bruteF(AB, 0);
        int t = (int)A.size() / 2;
        ll got = LLONG_MIN;
        vector<ll> HA;
        bruteH(A, 0, HA);
        for (int j = 0; j <= (int)A.size() && j <= t + 0; j++)
            if (HA[(size_t)j] > LLONG_MIN / 8) {
                ll v = HA[(size_t)j] + bruteF(B, t - j);
                if (v > got) got = v;
            }
        printf("counterexample A=[50,1] B=[100,99,1,1]\n");
        printf("  F_A(0)=%lld F_A(1)=%lld | F_B(0)=%lld F_B(1)=%lld F_B(2)=%lld\n",
               fA0, fA1, fB0, fB1, fB2);
        printf("  naive merge F_A(0)+F_B(0) = %lld  (expect 151)\n", naive);
        printf("  true F_{A.B}(0)           = %lld  (expect 200)\n", truth);
        printf("  composition max_j         = %lld\n", got);
        if (naive != 151 || truth != 200 || got != truth) {
            printf("FATAL: counterexample reproduction mismatch\n"); return 1;
        }
        printf("  => 反例复现一致；合成公式取到 200（退化归并只到 151）\n\n");
    }
    // ---- (b) 随机穷举：合成公式 + 凹性 ----
    for (int it = 0; it < 300; it++) {
        int p = 2 * (1 + rand() % 3);              // A 偶长 ∈ {2,4,6}
        int q = 1 + rand() % 5;                    // B 任意长
        vector<ll> A((size_t)p), B((size_t)q), AB;
        for (int i = 0; i < p; i++) A[(size_t)i] = 1 + rand() % 60;
        for (int i = 0; i < q; i++) B[(size_t)i] = 1 + rand() % 60;
        AB = A; AB.insert(AB.end(), B.begin(), B.end());
        int t = p / 2;
        vector<vector<ll> > HA((size_t)CMAX + 1);
        for (int c = 0; c <= CMAX; c++) bruteH(A, c, HA[(size_t)c]);
        for (int c = 0; c <= CMAX; c++) {
            ll got = LLONG_MIN;
            int jhi = min(p, t + c);
            for (int j = 0; j <= jhi; j++) {
                if (HA[(size_t)c][(size_t)j] <= LLONG_MIN / 8) continue;
                int cB = c + t - j;                // 必 ≥ 0
                if (cB < 0) { printf("FATAL: negative slack\n"); return 1; }
                ll v = HA[(size_t)c][(size_t)j] + bruteF(B, cB);
                if (v > got) got = v;
            }
            ll want = bruteF(AB, c);
            checks++;
            if (got != want) {
                bad++;
                printf("MISMATCH c=%d got=%lld want=%lld A=[", c, got, want);
                for (int i = 0; i < p; i++) printf("%lld%s", A[(size_t)i], i + 1 < p ? "," : "");
                printf("] B=[");
                for (int i = 0; i < q; i++) printf("%lld%s", B[(size_t)i], i + 1 < q ? "," : "");
                printf("]\n");
            }
        }
        // 凹性：F_A(c) 的差分必须非增
        vector<ll> f((size_t)CMAX + 1);
        for (int c = 0; c <= CMAX; c++) f[(size_t)c] = bruteF(A, c);
        for (int c = 0; c + 2 <= CMAX; c++)
            if (f[(size_t)c + 1] - f[(size_t)c] < f[(size_t)c + 2] - f[(size_t)c + 1]) { concbad++; break; }
    }
    printf("compose verify: %lld checks (%d random arrays x c∈[0,%d]), mismatches=%lld, concavity violations=%lld\n",
           checks, 300, CMAX, bad, concbad);
    if (bad || concbad) { printf("FATAL: compose verify failed\n"); return 1; }
    printf("compose verify OK: 合成公式 0 错、F_A 凹性 0 违反\n");
    return 0;
}

// ---- 反向槽位贪心（本轮新验的等价恒等式）----
//   k = t..1：把 a[2k-1], a[2k] 压入大根堆，弹最大计入答案。与正向贪心必须完全一致。
static ll fwdGreedy(const vector<ll> &b) {
    priority_queue<ll, vector<ll>, greater<ll> > h;
    ll s = 0;
    for (int x = 1; x <= (int)b.size(); x++) {
        h.push(b[(size_t)(x - 1)]); s += b[(size_t)(x - 1)];
        ll cap = (ll)((x + 1) / 2);
        if ((ll)h.size() > cap) { s -= h.top(); h.pop(); }
    }
    return s;
}
static ll backGreedy(const vector<ll> &b) {
    priority_queue<ll> h;                          // 大根
    ll s = 0;
    int t = (int)b.size() / 2;
    for (int k = t; k >= 1; k--) {
        h.push(b[(size_t)(2 * k - 2)]);
        h.push(b[(size_t)(2 * k - 1)]);
        s += h.top(); h.pop();
    }
    return s;
}
static int verify_backward() {
    srand(20261130u);
    long long bad = 0;
    for (int it = 0; it < 4000; it++) {
        int p = 2 * (1 + rand() % 7);
        vector<ll> b((size_t)p);
        for (int i = 0; i < p; i++) b[(size_t)i] = 1 + rand() % 1000;
        if (fwdGreedy(b) != backGreedy(b)) {
            bad++;
            printf("MISMATCH fwd=%lld back=%lld\n", fwdGreedy(b), backGreedy(b));
        }
    }
    vector<ll> ce;
    ce.push_back(50); ce.push_back(1); ce.push_back(100);
    ce.push_back(99); ce.push_back(1); ce.push_back(1);
    printf("backward verify: 4000 random even arrays, mismatches=%lld ; counterexample fwd=%lld back=%lld (expect 200/200)\n",
           bad, fwdGreedy(ce), backGreedy(ce));
    if (bad) { printf("FATAL: backward greedy mismatch\n"); return 1; }
    printf("backward verify OK\n");
    return 0;
}

// ===========================================================================
// 【第 5 轮·真落地】摘要段树：结点存 H_A(c,j)，合并用 §1 的合成公式
//   · 建成"2 元块"上的段树 ⇒ 每次合并**左儿子长度必为偶** ⇒ 公式恒可用
//   · c 只需 [0, len/2]（到 len/2 就饱和：容量 ⌈x/2⌉+len/2 ≥ len ⇒ 全取）
//   · 代价：结点 Θ(len²) 项，合并 Θ(len_L·len_R)；查询把 O(log) 个结点从左到右合并
//     ⇒ 单询问 Θ(m²)，**比朴素 Θ(m log m) 更差**。本模式的用途是"证明摘要可实现且正确"，
//       并把 Θ(m²) 的代价量出来（见 --verify-tree 的输出），不是加速。
// ===========================================================================
static const ll NEG = LLONG_MIN / 4;
struct Summ {
    int len;                                   // 元素个数（偶）
    int cmax;                                  // = len/2
    vector<vector<ll> > H;                     // H[c][j]，不可行 = NEG
    void init(int p) {
        len = p; cmax = p / 2;
        H.assign((size_t)cmax + 1, vector<ll>());
        for (int c = 0; c <= cmax; c++)
            H[(size_t)c].assign((size_t)p + 1, NEG);
    }
    inline ll Fval(int c) const {               // F_A(c) = max_j H_A(c,j)  （★ 别写成 H(c,0)=0）
        if (c > cmax) c = cmax;
        if (c < 0) return NEG;
        ll best = NEG;
        for (size_t j = 0; j < H[(size_t)c].size(); j++)
            if (H[(size_t)c][j] > best) best = H[(size_t)c][j];
        return best;
    }
    inline ll at(int c, int j) const {         // 越界/不可行 = NEG
        if (c < 0 || j < 0) return NEG;
        if (c > cmax) c = cmax;                // c 饱和
        if (j > len) return NEG;
        return H[(size_t)c][(size_t)j];
    }
};
static long long g_merge_ops = 0;              // 合并里做过的 (c,j,j1) 三元组数
// 合并：A·B，|A| 必须为偶
static Summ mergeSumm(const Summ &A, const Summ &B) {
    Summ R; R.init(A.len + B.len);
    int t1 = A.len / 2;
    for (int c = 0; c <= R.cmax; c++) {
        int jhi = min(R.len, R.cmax + c);      // j 的上界 = min(len, cap(A·B) + c)（★ 不是 t1+c）
        for (int j = 0; j <= jhi; j++) {
            ll best = NEG;
            int j1hi = min(A.len, t1 + c);
            if (j < j1hi) j1hi = j;
            for (int j1 = 0; j1 <= j1hi; j1++) {
                ll a = A.at(c, j1);
                if (a <= NEG) continue;
                ll b = B.at(c + t1 - j1, j - j1);
                if (b <= NEG) continue;
                g_merge_ops++;
                if (a + b > best) best = a + b;
            }
            R.H[(size_t)c][(size_t)j] = best;
        }
    }
    return R;
}
static Summ leaf2(ll v1, ll v2) {               // 一个 2 元块
    Summ R; R.init(2);
    R.H[0][0] = 0; R.H[0][1] = max(v1, v2);     // c=0: 只能取 1 张
    R.H[1][0] = 0; R.H[1][1] = max(v1, v2);
    R.H[1][2] = v1 + v2;                        // c=1: 两张都能取
    return R;
}
static vector<Summ> g_tree[2];                  // ★ 两棵树：相位 0 = 块(1,2)(3,4)…；相位 1 = 块(2,3)(4,5)…
static int g_sz[2] = {0, 0};                    // 起点 l 的奇偶决定用哪棵（配对相位）
static void buildTree(const vector<ll> &a, int ph) {   // a 1-based
    int n = (int)a.size() - 1;
    int nb = (n - ph) / 2;                      // 该相位下的块数
    if (nb < 0) nb = 0;
    int sz = 1; while (sz < nb) sz <<= 1;
    g_sz[ph] = sz;
    g_tree[ph].assign((size_t)2 * sz, Summ());
    for (int i = 0; i < sz; i++) {
        if (i < nb) {
            int p1 = 2 * i + 1 + ph, p2 = p1 + 1;
            g_tree[ph][(size_t)(sz + i)] = leaf2(a[(size_t)p1], a[(size_t)p2]);
        } else { Summ e; e.init(0); e.cmax = 0; e.H.assign(1, vector<ll>(1, 0)); g_tree[ph][(size_t)(sz + i)] = e; }
    }
    for (int i = sz - 1; i >= 1; i--) {
        const Summ &L = g_tree[ph][(size_t)(2 * i)], &Rr = g_tree[ph][(size_t)(2 * i + 1)];
        if (L.len == 0) { g_tree[ph][(size_t)i] = Rr; continue; }
        if (Rr.len == 0) { g_tree[ph][(size_t)i] = L; continue; }
        g_tree[ph][(size_t)i] = mergeSumm(L, Rr);
    }
}
// 查询块区间 [bl,br]（0-based，闭）⇒ 该偶长段的摘要
static Summ queryBlocks(int ph, int bl, int br) {
    int l = bl + g_sz[ph], r = br + g_sz[ph] + 1;
    vector<Summ> Ls, Rs;
    while (l < r) {
        if (l & 1) { Ls.push_back(g_tree[ph][(size_t)l]); l++; }
        if (r & 1) { r--; Rs.push_back(g_tree[ph][(size_t)r]); }
        l >>= 1; r >>= 1;
    }
    for (size_t i = Rs.size(); i-- > 0;) Ls.push_back(Rs[i]);
    Summ res = Ls[0];
    for (size_t i = 1; i < Ls.size(); i++) res = mergeSumm(res, Ls[i]);
    return res;
}
// 主解同款朴素（对照用，独立实现）
static ll naiveQuery(const vector<ll> &a, int l, int r) {
    int m = r - l + 1, t = m >> 1;
    ll base = 0;
    for (int p = l + 2 * t; p <= r; p++) base += a[(size_t)p];
    priority_queue<ll, vector<ll>, greater<ll> > h;
    ll sum = 0;
    for (int x = 1; x <= 2 * t; x++) {
        ll v = a[(size_t)(l + x - 1)];
        h.push(v); sum += v;
        ll cap = (ll)((x + 1) >> 1);
        if ((ll)h.size() > cap) { sum -= h.top(); h.pop(); }
    }
    return base + sum;
}
static int verify_tree(int n) {
    if (n < 2) n = 2;                           // 硬闸：不留非法 n（负/0/1 都抬到 2）
    if (n & 1) n++;                             // 段树建在 2 元块上 ⇒ 偶
    srand(97531u);
    vector<ll> a((size_t)n + 1, 0);
    for (int i = 1; i <= n; i++) a[(size_t)i] = 1 + rand() % 1000;
#ifdef PROBE
    double t0 = nowsec();
#endif
    buildTree(a, 0); buildTree(a, 1);
#ifdef PROBE
    double t1 = nowsec();
#endif
    long long checks = 0, bad = 0;
    for (int l = 1; l + 1 <= n; l++) {          // 偶数 m
        for (int r = l + 1; r <= n; r += 2) {
            int ph = (l & 1) ? 0 : 1;                 // 相位：l 奇 ⇒ 块从 1 起配对
            int bl = (l - 1 - ph) / 2, br = (r - 2 - ph) / 2;
            Summ s = queryBlocks(ph, bl, br);
            ll got = s.Fval(0), want = naiveQuery(a, l, r);
            checks++;
            if (got != want) {
                bad++;
                if (bad <= 5) printf("MISMATCH l=%d r=%d got=%lld want=%lld\n", l, r, got, want);
            }
        }
    }
    // 奇数 m：base(a_r) + 偶长前缀 [l, r-1]
    for (int l = 1; l + 2 <= n; l++) {
        for (int r = l + 2; r <= n; r += 2) {
            int ph = (l & 1) ? 0 : 1;
            int bl = (l - 1 - ph) / 2, br = (r - 3 - ph) / 2;
            Summ s = queryBlocks(ph, bl, br);
            ll got = s.Fval(0) + a[(size_t)r], want = naiveQuery(a, l, r);
            checks++;
            if (got != want) {
                bad++;
                if (bad <= 5) printf("MISMATCH(odd) l=%d r=%d got=%lld want=%lld\n", l, r, got, want);
            }
        }
    }
    printf("tree verify: n=%d, all even+odd ranges: %lld checks, mismatches=%lld\n", n, checks, bad);
    printf("  merge ops = %lld (%.1f per check) => Θ(m²) 规模\n", g_merge_ops,
           (double)g_merge_ops / (double)(checks ? checks : 1));
#ifdef PROBE
    printf("  build %.4f s (含 Σ 结点 Θ(len²) 建表)\n", t1 - t0);
#endif
    if (bad) { printf("FATAL: tree digest mismatch\n"); return 1; }
    printf("tree verify OK\n");
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--verify-tree") == 0) return verify_tree(argc > 2 ? atoi(argv[2]) : 64);
    if (argc > 1 && strcmp(argv[1], "--verify-compose") == 0) return verify_compose();
    if (argc > 1 && strcmp(argv[1], "--verify-backward") == 0) return verify_backward();
    if (argc > 1 && strcmp(argv[1], "--selftest-p") == 0) return selftest_persist();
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
