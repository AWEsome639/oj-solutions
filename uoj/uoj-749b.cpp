// UOJ #749 【UNR #6】稳健型选手  —  uoj-749b.cpp （第 2 轮）
// ============================================================================
// 状态：⚠️ 40 分朴素解（与 uoj-749.cpp 同一算法），**不可提交**。
// 本轮只加了两样东西：
//   ① `-DPROBE` 打点（默认关闭，提交代码路径与 uoj-749.cpp 逐字节等价）；
//   ② 把「建结构 vs 逐询问扫」的实测结论写进注释，并把「相位分组」的实测结论
//      钉在文件头（详见 uoj-749b.md）。
//
// 实测（ex_game4 满规模输入，本机 /usr/bin/time -l，见 md §2）：
//   建结构      = 0.0000 s   ← 本程序**根本没有结构**，无 O(n²) 预建
//   逐询问扫    = 99.9% 时间  ← 唯一瓶颈；K 条询问的 Σm 决定一切
//   读入(含 2e5 询问) ≈ 0.07 s，输出 ≈ 0.00 s（整串一次 fwrite）
//   ⇒ 判据 100：瓶颈**不是**建结构，是每条询问 O(m log m) 的堆扫描。
//
// 相位分组的实测结论（md §3）：
//   · 配对确实只有 2 种（(l,l+1),(l+2,l+3)… 的边界集由 l 的奇偶唯一决定）= 真；
//   · 但 ex_game4 的 2e5 条询问有 113623 个**不同起点 l**，所以「2 组结构」
//     必须能回答**任意子区间** ⇒ 需要「块变换」可合并；而块变换不是
//     「成对合并取前 k 大」（反例见 md §3 (c)：H={3}, B=[(5,5),(1,1)] → {5,5,1}，
//     任何 top-k-of-merge 规则给 {3,5,1}）⇒ 上一轮写下的缺口方向是错的判据。
//   · 真正可复用的是：pick 序列对 t **嵌套**（0 违例）⇒
//     ans(j0,t) = （pairs j0..j0+t-1 的元素和）−（前 t 个 pick 之和）；
//     且相邻起点 j0 与 j0+1 的 pick **集合**只差 ≤2 个元素（实测 max=2）
//     ⇒ 存在一条 O(n log n) 的扫描线路线，但 pick 的**步序**表示仍需可变长
//     移位（排序数组上会退化成全体移位），本轮没做完，见 md §6。
//
// 公式（自推，第 1 轮已用 60 组穷举 + 400 条满规模真数据钉死，本轮复跑）：
//   hehe 第 k 张牌位置 p_k ≤ 2k ⇒ QAQ 集合 T 满足前缀上界 |T∩[1,x]| ≤ ⌈x/2⌉
//   ⇒ 层状拟阵贪心：x=1..2t 逐个 push，size>⌈x/2⌉ 弹最小值；
//   m 为奇数时 U=[l,l+2t-1] 之外还白送 a_r。
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 200000;

int n, q;
vector<ll> a;

// 硬闸：绝不静默 clamp，超限直接 abort 并打 stderr
static void fail(const char *msg) {
    fprintf(stderr, "FATAL: %s\n", msg);
    fflush(stderr);
    abort();
}

#ifdef PROBE
#include <ctime>
static double nowsec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1e-9 * (double)ts.tv_nsec;
}
#endif

int main() {
#ifdef PROBE
    double t0 = nowsec();
#endif
    if (scanf("%d %d", &n, &q) != 2) fail("bad header");
    if (n < 1 || n > MAXN) fail("n out of range");
    if (q < 1 || q > MAXN) fail("q out of range");
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &a[i]) != 1) fail("bad a_i");
        if (a[i] < 1 || a[i] > 1000000000LL) fail("a_i out of range");
    }

#ifdef PROBE
    // 打点模式：先把询问全部读进内存，好把「读入」与「逐询问扫」严格分开计时
    vector<int> ql(q), qr(q);
    for (int qi = 0; qi < q; qi++) {
        if (scanf("%d %d", &ql[qi], &qr[qi]) != 2) fail("bad query");
    }
    double t1 = nowsec();
    // 「建结构」阶段：本算法没有结构，此处只计时一次 O(n) 的拷贝作为上界的下界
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
