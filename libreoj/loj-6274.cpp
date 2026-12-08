// LibreOJ #6274 数字  (NiroBC, 数位 DP + 打包装箱)
// 题意：给定 T, Lx <= Rx, Ly <= Ry, 求 #{
//          x & y : Lx <= x <= Rx, Ly <= y <= Ry, x | y = T }（不同取值只算一次）。
// 数据：0 <= T, Lx, Rx, Ly, Ry < 2^60，打包测试。
//
// ---------------------- 一、把 (x, y) 换成 (a, s) ----------------------
// 记 a = x & y，竖式逐位分析 x|y = T：
//   * T 的某位为 0 ⇒ x、y 该位都必须为 0（否则或起来不为 0）。
//   * T 的某位为 1 ⇒ 该位在 x、y 中至少一个为 1：
//         a 该位为 1 ⇔ x、y 该位都为 1（"双填"）；
//         a 该位为 0 ⇔ x、y 该位恰有一个是 1（"单填"）。
// 于是对固定的 a（要求 a ⊆ T，即 a & ~T == 0），令 T' = T & ~a，则
//         (x, y) 满足 x|y = T 且 x&y = a
//     ⇔ x = a | s,  y = a | (T' & ~s),  其中 s ⊆ T'（s 是"单填位中分给 x 的那些位"）。
// 双射：给定 (x, y)，s = x & T' 唯一；给定 (a, s)，(x, y) 唯一。
// 因此答案 = #{ a ⊆ T : ∃ s ⊆ T & ~a，使 a|s ∈ [Lx,Rx] 且 a|(T&~a&~s) ∈ [Ly,Ry] }。
// 注意 s 只在"a 的 0 位"上取值，a 一旦定下，x 各独立位只剩两种可能。
//
// ---------------------- 二、数位 DP 的状态 ----------------------
// 从高位到低位（59..0）同时摆放 a 与 s 的当前位；对 x、y 各记两个 0/1 标志：
//   g = 1：此前已确定"严格大于下界的前缀"（此后低位随便填都仍 >= 下界）
//   l = 1：此前已确定"严格小于上界的前缀"（此后低位随便填都仍 <= 上界）
//   g = 0 时前缀必须与下界前缀逐位相等 ⇒ 本位 x_i 不得小于 Lx_i；
//   l = 0 时前缀必须与上界前缀逐位相等 ⇒ 本位 x_i 不得大于 Rx_i。
// 若允许的位都取到，则路径存活；反之必然出现"前缀小于下界/大于上界"。
// 于是：路径存活  ⇔  Lx <= x <= Rx（y 同理）。
// 正确性要点：一旦 g=1，后面任何位都不会使 x 跌回下界之下（高位的"大"不会被低位抵消），
// 所以这两个标志是充分的；且标志一旦置 1 就永久为 1（单调），状态数 16。
//
// 对每个 a，s 有多种取法，本 DP 要数"a"而不是数"(a,s)"。
// 做法：状态用一个 16 位掩码 R 表示"当前 a 前缀下，s 的可选前缀所能到达的标志状态集合"。
//   T_i = 0：a_i 必须 0，s_i 必须 0（s ⊆ T' 而 T'_i = 0）——确定性转移。
//   T_i = 1：a_i = 1（双填，x_i = y_i = 1）——确定性转移，a 的这一位算一次；
//            a_i = 0（单填）——s_i 取 0 或 1 两种都保留，
//                            i.e. (x_i,y_i) = (0,1) 或 (1,0)，两种都并入同一个新掩码。
//   注意 a_i = 0 时 s 的两个分支对同一个 a 值只能计一次，所以两个分支要先并成同一个掩码。
// dp[R] = 使"可达标志集合恰为 R"的 a 前缀个数（高位部分已定）；逐位转移，共 2^popcount(T)
// 条路径（即所有 a ⊆ T），最后求和即答案。
//
// ---------------------- 三、剪掉被支配的状态（保证复杂度） ----------------------
// 标志越多越自由：若状态 t 的每个标志都 >= 状态 s 对应标志（即 (t & s) == s），
// 则从 t 出发可行的任意后缀，从 s 出发也可行（本位合法性只随标志变宽松，
// 且转移后新状态仍逐位 >=），故 s 可删去，只保留"极大元"（反链）。
// 4 个标志的布尔格中反链最大为 C(4,2) = 6 个元素，极大元种类数 = 4 元集合的反链数
// = 168（Dedekind 数 M(4)），所以每层掩码数 <= 168，每层单个掩码 <= 6 个状态。
// 复杂度：O(60 * 168 * 6 * 3)，常数极小；空间 O(2^16)（仅用两个 65536 数组）。
// 计数上界：a ⊆ T 且 T < 2^60 ⇒ 答案 <= 2^60 < 2^63，用 unsigned long long 存，
// 中间 dp 值之和同样不超过 2^60，不会溢出。
//
// ---------------------- 四、边界自查 ----------------------
// * T = 0：唯一 a = 0、s = 0，x = y = 0；答案 = [0 ∈ [Lx,Rx] 且 0 ∈ [Ly,Ry]]。
// * Lx = Ly = 0（Subtask 1 限制）：仍走同一套 DP，无特殊分支。
// * popcount(T) <= 15（Subtask 2）：同上，答案 <= 2^15。
// * 全区间 [0, 2^60-1]：任意 a ⊆ T 都可行，答案 = 2^popcount(T)（已本地对拍验证）。
// * 不使用 clamp、不使用 int 右移超过 31 位：所有位移量 i ∈ [0,59]，操作数为 unsigned long long。

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static ull T, Lx, Rx, Ly, Ry;

// 单轴一步转移：g/l 为当前标志，b 为本位取值，lb/rb 为上下界本位。
// 返回下一状态 (g'<<1)|l'，非法返回 -1。
static inline int stepOne(int g, int l, int b, int lb, int rb) {
    int g2, l2;
    if (!g) {
        if (b < lb) return -1;          // 前缀已小于下界 ⇒ x < Lx，非法
        g2 = (b > lb) ? 1 : 0;          // 本位变大 ⇒ 从此严格大于下界
    } else {
        g2 = 1;                          // 已严格大于，低位随便
    }
    if (!l) {
        if (b > rb) return -1;          // 前缀已大于上界 ⇒ x > Rx，非法
        l2 = (b < rb) ? 1 : 0;
    } else {
        l2 = 1;
    }
    return (g2 << 1) | l2;
}

// transTbl[state][x bit][y bit] -> next state, -1 表示死
static int transTbl[16][2][2];

// 按第 i 位重建转移表
static inline void buildTrans(int i) {
    int lbx = (int)((Lx >> i) & 1ULL), rbx = (int)((Rx >> i) & 1ULL);
    int lby = (int)((Ly >> i) & 1ULL), rby = (int)((Ry >> i) & 1ULL);
    for (int st = 0; st < 16; ++st) {
        int gx = (st >> 3) & 1, lx = (st >> 2) & 1;
        int gy = (st >> 1) & 1, ly = st & 1;
        for (int xb = 0; xb < 2; ++xb) {
            int nx = stepOne(gx, lx, xb, lbx, rbx);
            for (int yb = 0; yb < 2; ++yb) {
                if (nx < 0) { transTbl[st][xb][yb] = -1; continue; }
                int ny = stepOne(gy, ly, yb, lby, rby);
                if (ny < 0) { transTbl[st][xb][yb] = -1; continue; }
                transTbl[st][xb][yb] = (nx << 2) | ny;
            }
        }
    }
}

// 把掩码 mask 按 (xb, yb) 走一步，得到新掩码
static inline int applyMask(int mask, int xb, int yb) {
    int nm = 0, m = mask;
    while (m) {
        int st = __builtin_ctz((unsigned)m);
        m &= m - 1;
        int ns = transTbl[st][xb][yb];
        if (ns >= 0) nm |= 1 << ns;
    }
    return nm;
}

// 只保留极大元：若掩码中另有状态 t 逐位 >= s（(t & s) == s 且 t != s），则 s 可删
static inline int canon(int m) {
    if ((m & (m - 1)) == 0) return m;   // 空或单点无需处理
    for (int s = 0; s < 16; ++s) {
        if (!((m >> s) & 1)) continue;
        for (int t = 0; t < 16; ++t) {
            if (t == s || !((m >> t) & 1)) continue;
            if ((t & s) == s) {         // t 支配 s
                m &= ~(1 << s);
                break;
            }
        }
    }
    return m;
}

int main() {
    if (scanf("%llu %llu %llu %llu %llu", &T, &Lx, &Rx, &Ly, &Ry) != 5) return 0;

    static ull dp[1 << 16], nd[1 << 16];
    vector<int> act, nact;
    dp[1] = 1;                 // 初始：只有状态 0（四个标志全 0，前缀与上下界都相等）
    act.push_back(1);

    for (int i = 59; i >= 0; --i) {
        buildTrans(i);
        int tb = (int)((T >> i) & 1ULL);
        for (size_t k = 0; k < act.size(); ++k) {
            int mask = act[k];
            ull c = dp[mask];
            if (tb == 0) {
                // a_i = 0, s_i = 0 ⇒ x_i = y_i = 0
                int nm = canon(applyMask(mask, 0, 0));
                if (nm) {
                    if (!nd[nm]) nact.push_back(nm);
                    nd[nm] += c;
                }
            } else {
                // (1) a_i = 1：双填，x_i = y_i = 1。（s 位无意义，取 0）
                int nm = canon(applyMask(mask, 1, 1));
                if (nm) {
                    if (!nd[nm]) nact.push_back(nm);
                    nd[nm] += c;
                }
                // (2) a_i = 0：单填，x_i = 1, y_i = 0  或  x_i = 0, y_i = 1。
                // 两个分支属于同一个 a，必须先并成同一掩码，只累加一次 c。
                int m0 = applyMask(mask, 1, 0);
                int m1 = applyMask(mask, 0, 1);
                nm = canon(m0 | m1);
                if (nm) {
                    if (!nd[nm]) nact.push_back(nm);
                    nd[nm] += c;
                }
            }
        }
        // 滚动：清掉旧的 dp，把 nd 搬进来并清零
        for (size_t k = 0; k < act.size(); ++k) dp[act[k]] = 0;
        for (size_t k = 0; k < nact.size(); ++k) { dp[nact[k]] = nd[nact[k]]; nd[nact[k]] = 0; }
        act.swap(nact);
        nact.clear();
    }

    ull ans = 0;
    for (size_t k = 0; k < act.size(); ++k) ans += dp[act[k]];
    printf("%llu\n", ans);
    return 0;
}
