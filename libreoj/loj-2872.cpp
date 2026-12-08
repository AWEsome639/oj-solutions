// LibreOJ #2872 「JOISC 2014 Day1」巴士走读 (バス通学)
// C++14, O(M log M + Q log M)
//
// ============================ 题意重述 ============================
// N 个站点，M 辆巴士，第 i 辆：时刻 X_i 从 A_i 出发，时刻 Y_i 到达 B_i。
// 换乘可瞬时完成：到达时刻 t 就能赶上 t 时刻出发的车（即 Y_prev <= X_next 即可）。
// 走读指从 1 号站出发，用至少一辆车，最终到达 N 号站。
// 给 Q 个询问 L：在“到达 N 的时刻 <= L”的前提下，最晚可以什么时刻到达 1 号站？
// 做不到输出 -1。
//
// ============================ 关键转化 ============================
// 一条可行方案 <=> 一串巴士 e1..ek 满足
//   (1) A_{e1} = 1,  B_{ek} = N
//   (2) B_{e_i} = A_{e_{i+1}} 且 Y_{e_i} <= X_{e_{i+1}}      (能接上)
//   (3) Y_{ek} <= L                                          (按时到校)
// 此时“最晚到达 1 号站的时刻”恰好是 X_{e1}：早于它出发赶不上头班车，
// 正好它出发可以上车，再晚就赶不上（到 1 号站晚了只能坐更晚的车，不可能更优）。
// 于是   ans(L) = max{ X_{e1} : 存在可行链，且 Y_{ek} <= L }。
// 记 dp[j] = “以第 j 辆车收尾的链中，X_{e1} 的最大值”（不可行记 -1），则
//   ans(L) = max{ dp[j] : B_j = N 且 Y_j <= L }，空集则 -1。
//
// ============================ dp 的递推与正确性 ============================
// 定义 dp[j] = max over 所有以 j 收尾的可行链 of X_{e1}。
// 边界（链长 1）：若 A_j = 1，则 dp[j] >= X_j。
// 转移：若链长 >= 2，则前驱是某辆 i，B_i = A_j 且 Y_i <= X_j，且 dp[j] >= dp[i]。
//   故  dp[j] = max( best[A_j], A_j == 1 ? X_j : -1 )，
//   其中 best[v] = max{ dp[i] : B_i = v 且 Y_i <= X_j }（对当前 X_j 而言）。
// 正确性（自己证的，写下来）：
//   * 归纳方向：按 X 升序处理车。任何“可作前驱”的车 i 满足 Y_i <= X_j，
//     又 X_i < Y_i（题设），故 X_i < X_j，即 i 必然已经被处理过、dp[i] 已定型。
//     => 转移不依赖未来，按 X 升序扫描是合法的拓扑序（时间严格递增 => DAG）。
//   * 完备性：任一可行链 e1..ej 沿链前缀归纳，dp[e_m] >= X_{e1}（每一步要么是
//     起点 X_{e1}，要么由前驱 best 传来），故 dp[j] >= X_{e1}，不会漏解。
//   * 可靠性：dp 里任何值都对应一条真实可行链（链长 1 直接成立；长链由“前驱
//     的链 + 当前车”拼成，Y_i <= X_j 保证接得上），故 dp 值都可实现，不会多解。
//   * best[v] 的正确性：best 只增不减，且只吸收“Y_i <= 当前 X_j”的车；由于
//     X 升序而 Y 阈值单调递增，用按 Y 升序的指针一次扫过即可，不回退。
//   * 最后一个不等号 Y_{ek} <= L 是“到达即可”，故 ans 取 Y_j <= L 的前缀 max，
//     不是 <。样例 2 的 L=6 用 Y=6 的车、答案 1 正是卡这个端点。
//
// 复杂度：排序 O(M log M)；主扫描 O(M)；对 B_j = N 的车建 (Y, dp) 表排序后
// 前缀 max，每个询问二分 O(log M)。总计 O(M log M + Q log M)，空间 O(N + M)。
//
// ============================ 子任务覆盖表 ============================
// | 子任务 | 限制                    | 本解法                                        |
// |--------|-------------------------|-----------------------------------------------|
// | 1 (20) | N,M<=2000, Q=1          | 通过：O(M log M)，单询问只是一次二分           |
// | 2 (15) | N,M<=2000               | 通过：同上，Q 次二分                           |
// | 3 (15) | 全量, Q=1               | 通过：M=3e5 排序 + O(M) 扫描                   |
// | 4 (50) | 全量                    | 通过：O(M log M + Q log M)，3e5/1e5 稳过        |
// 数据范围：2<=N<=1e5, 1<=M<=3e5, 0<=X_i<Y_i<86400000, 1<=Q<=1e5,
//           0<=L_i<86400000。时刻均 < 86400000 < 2^31，int 足够；第 10 条
//           （>> b, b>=32 是 UB）本解法没有使用移位，无此类隐患。
//
// ============================ 边界情况 ============================
// * 没有任何车能到达 N：答案表为空 => 全 -1。
// * dp[j] = -1（从 1 号站接不上这辆车）：不进入 best，也不能当作答案。
//   由于 X >= 0，用 -1 当哨兵不会与合法值冲突。
// * 允许重复经过 1 号站 / N 号站：best 里自然包含，无需特判。
// * 端点相等（Y_prev == X_next，或 Y_ek == L）：一律取 <=，不 clamp。
// * 1 号站有多辆车同时出发、同一站点多条平行边：按 X 升序处理互不影响。
// * 输入规模大：用 fread 快读，输出一次 putchar 缓冲。

#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 300005;
static const int MAXN = 100005;

struct Bus {
    int a, b, x, y;
};

static Bus bus_[MAXM];
static int orderX[MAXM];   // 按出发时刻 X 升序
static int orderY[MAXM];   // 按到达时刻 Y 升序
static int dp_[MAXM];
static int best_[MAXN];

// 答案表：所有 B_j = N 的车 (Y_j, dp[j])，按 Y 升序后做前缀 max
struct AnsPair {
    int y;   // 到达 N 的时刻
    int v;   // 该链的最晚出发时刻
};
static AnsPair ansTab[MAXM];

// ---------------- 快读 ----------------
static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
static inline int readInt() {
    int c;
    do {
        if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
        c = ibuf[ipos++];
    } while (c != '-' && (c < '0' || c > '9'));
    int sgn = 1;
    if (c == '-') { sgn = -1; 
        do {
            if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
            c = ibuf[ipos++];
        } while (c < '0' || c > '9');
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) break; }
        c = ibuf[ipos++];
    }
    return v * sgn;
}

int main() {
    int N = readInt();
    int M = readInt();
    if (N < 0) return 0;
    for (int i = 0; i < M; i++) {
        bus_[i].a = readInt();
        bus_[i].b = readInt();
        bus_[i].x = readInt();
        bus_[i].y = readInt();
        orderX[i] = i;
        orderY[i] = i;
    }

    // 1) 两个拓扑索引：X 升序（处理车），Y 升序（激活车到 best 里）
    sort(orderX, orderX + M, [](int p, int q) {
        if (bus_[p].x != bus_[q].x) return bus_[p].x < bus_[q].x;
        return p < q;
    });
    sort(orderY, orderY + M, [](int p, int q) {
        if (bus_[p].y != bus_[q].y) return bus_[p].y < bus_[q].y;
        return p < q;
    });

    // 2) 主扫描：best[v] = max{ dp[i] : B_i = v 且 Y_i <= 当前 X }
    for (int v = 1; v <= N; v++) best_[v] = -1;
    int ptr = 0;   // orderY 指针，只前进
    int nAns = 0;
    for (int oi = 0; oi < M; oi++) {
        int j = orderX[oi];
        int xj = bus_[j].x;
        // 激活所有 Y_i <= xj 的车作前驱：X_i < Y_i <= xj => 已定型
        while (ptr < M && bus_[orderY[ptr]].y <= xj) {
            int i = orderY[ptr];
            int bi = bus_[i].b;
            if (dp_[i] > best_[bi]) best_[bi] = dp_[i];
            ptr++;
        }
        // 链长 1 的起点：从 1 号站直接上这辆车
        int cur = best_[bus_[j].a];
        if (bus_[j].a == 1 && bus_[j].x > cur) cur = bus_[j].x;
        dp_[j] = cur;
        // 这辆车到达 N 即成完整方案：记 (Y_j, dp[j])
        if (bus_[j].b == N && cur >= 0) {
            ansTab[nAns].y = bus_[j].y;
            ansTab[nAns].v = cur;
            nAns++;
        }
    }

    // 3) 答案表按“到达 N 的时刻”排序，原地做前缀 max
    //    （条件 Y_ek <= L 是“到达即可”，故取 <= 而非 <，端点必须闭合）
    sort(ansTab, ansTab + nAns, [](const AnsPair &p, const AnsPair &q) {
        if (p.y != q.y) return p.y < q.y;
        return p.v < q.v;
    });
    for (int i = 1; i < nAns; i++)
        if (ansTab[i].v < ansTab[i - 1].v) ansTab[i].v = ansTab[i - 1].v;

    // 4) 逐询问二分：最新的 Y <= L
    int Q = readInt();
    if (Q < 0) Q = 0;
    for (int qi = 0; qi < Q; qi++) {
        int L = readInt();
        int lo = 0, hi = nAns;   // 找 y <= L 的右端（第一个 < 的边界）
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (ansTab[mid].y <= L) lo = mid + 1; else hi = mid;
        }
        int ans = (lo == 0) ? -1 : ansTab[lo - 1].v;
        // 输出
        if (ans < 0) { putchar('-'); putchar('1'); }
        else {
            char tmp[16]; int len = 0;
            if (ans == 0) tmp[len++] = '0';
            while (ans > 0) { tmp[len++] = char('0' + ans % 10); ans /= 10; }
            while (len > 0) putchar(tmp[--len]);
        }
        putchar('\n');
    }
    return 0;
}
