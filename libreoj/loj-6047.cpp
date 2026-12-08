// LOJ #6047 「雅礼集训 2017 Day10」决斗
// 题意：N 个侏儒在环上顺时针编号 1..N；N 个精灵，精灵 k 的"家"是 A_k。
//       Slavko 任选精灵入场顺序；每个精灵从 A_k 起顺时针找第一个空位坐下。
//       求最多有多少个精灵坐到的侏儒力量比自己小（力量互不相同）。
//
// ---------------- 正确性证明（自己推导，非抄题解） ----------------
//
// 记 d[x] = #{k : A_k = x}（家为 x 的精灵个数），sum d[x] = N。
//
// 引理 1（可实现性 ⇔ 存在不被打断的断点）
//   一个双射 f: 精灵→座位 能由某个入场顺序实现，当且仅当存在位置 q，使得把环从 q 之后
//   切开、按 q+1,q+2,...,q-1,q 的线性次序看，每个精灵都坐在"不低于自己家"的位置。
//   证明 (⇐)：按坐位在线性序中的升序依次入场。精灵 x 入场时，它要走过的区间
//     [home_x, seat_x) 内每个座位都属于"坐位更小"的精灵 ⇒ 已坐满；而 seat_x 自身尚未
//     被占（坐位严格更大的精灵都还没入场）。于是 x 恰好停在 seat_x。
//   证明 (⇒)：取最后入场的精灵 x，它的座位记为 q。在 x 入场时 q 还是空位，所以任何
//     别的精灵若走过 q 就会停在 q，矛盾。故其它精灵的行走区间都不含 q，即它们在线性序
//     q+1..q 中都满足 seat >= home；x 坐在该线性序的最后一个位置 q，也满足。
//
// 引理 2（断点取前缀和最小值即可，且所有可行断点等价）
//   对 q 取线性序 q+1..q 时，该线性实例可行的充要条件是"每个前缀里家的个数 >= 前缀
//   长度"（Hall；精灵只能向右坐，故前缀必须能自给）。令 P_i = (#{x <= i} 家的个数) - i
//   （P_0 = 0，P_N = 0），"从 q+1 起每个前缀 >= 0"等价于 P_t >= P_q 对一切 t 成立，即
//   q 取在 P 的全局最小值处。
//   所有可行断点 = P 的全体全局最小点。相邻两个最小点之间的段满足 sum(d-1) = 0 且段内
//   前缀和 >= 0（自洽平衡段）；该段是 Hall 取等的紧集：段外精灵的家都在段之后、不能左移
//   进段，所以段内精灵只能坐满段内、不能坐到段外。故整个线性实例按段独立分解。断点在
//   不同最小点之间轮换只是循环平移这些段，各段最优值之和不变 ⇒ 所有可行断点的最优值
//   相同（这也解释了为什么任取一个最小点都对）。同时它保证贪心过程中 S 恒非空。
//
// 引理 3（线性情形的贪心最优；前提：该线性实例可行，即 S 恒非空）
//   在线性序上从左到右处理座位，维护"家 <= 当前位置且尚未落座"的精灵集合 S（按力量）。
//   设当前侏儒力量 g：
//     (a) 若 S 中存在力量 > g 的精灵：让其中力量最小的 x 坐这里（胜）；
//     (b) 否则：让 S 中力量最小的 w 坐这里（必败）。
//   证明（对位置归纳 + 交换论证）：设最优解 OPT 与贪心在前 p-1 个位置一致。
//     (a) OPT 在 p 放 y ∈ S。若 y = x 则毕。否则
//         · OPT 在 p 胜（y > g）：因 x 是 S 中"能胜的最小者"，有 x <= y。交换 x,y：
//           p 处 x > g 仍胜；x 原位置 q > p，y 去 q 仍合法（home_y <= p < q）且 y >= x，
//           x 在 q 能胜则 y 更能胜 ⇒ 不降。
//         · OPT 在 p 败（y < g）：x 必在 q > p。交换后 p 由败转胜（+1）；q 处换 y，
//           合法且最多由胜转败（-1）⇒ 不降。
//     (b) 任何解在 p 都只能用 S 里的精灵，故 p 必败。OPT 在 p 放 y，若 y != w 则 w 在
//         q > p。交换：p 处 w <= y < g 仍败；q 处 y >= w，w 能胜则 y 更能胜 ⇒ 不降。
//   ⇒ 贪心与某个最优解逐位置一致，故最优。
//
// 综合引理 1~3：取 P 的全局最小值处 k 作断点，线性贪心的结果就是环上答案；贪心每一步
// 用掉一个精灵、共 N 步，正是一个完整双射，且无人跨过 k（引理 1 ⇐ 说明它可被某入场
// 顺序实现），所以结果可达，同时由引理 2 它也是上界。
//
// ---------------- 复杂度 ----------------
//   O(N log N) 时间（multiset 插入/删除/upper_bound），O(N) 内存。
//   N <= 5e5；力量值 ∈ [1,1e9] 用 int；前缀和 <= N 也用 int，无溢出。
//   注意：本题"输入的力量值互不相同"，但下面用 multiset + upper_bound（严格大于），
//   即使出现相等也不会误判，不依赖该保证的强形式。
//
// ---------------- 端点/退化自检 ----------------
//   N = 1：P_1 = 0 取 k = 1，循环恰好把位置 1 处理一次；
//   A 全为 1：d[1]=N，P_i = N - i，最小值在 i = N ⇒ 断点 k = N，线性序即 1..N；
//   A 是排列：所有 d = 1，P 恒为 0，取 k = 1（首个严格最小），线性序 2..N,1；
//   循环体 k = k % N + 1 恰好 N 步覆盖整环一次（不重不漏）；ms 每次非空由引理 2 的
//   Hall 条件保证（断点处每个前缀家的个数 >= 前缀长度）。

#include <bits/stdc++.h>
using namespace std;

namespace io {
static const int BUFSZ = 1 << 16;
static char buf[BUFSZ];
static int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFSZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
}  // namespace io

int main() {
    int n = io::readInt();
    vector<int> A(n + 1), gnome(n + 1), elf(n + 1), d(n + 1, 0);
    for (int i = 1; i <= n; ++i) { A[i] = io::readInt(); ++d[A[i]]; }
    for (int i = 1; i <= n; ++i) gnome[i] = io::readInt();
    for (int i = 1; i <= n; ++i) elf[i] = io::readInt();

    // 断点 k：P_i = (前缀家的个数) - i 的全局最小处（首个严格最小；P_N = 0 保证 1..n 内必有）
    int k = 1, mn = INT_MAX, s = 0;
    for (int i = 1; i <= n; ++i) {
        s += d[i];
        if (s - i < mn) { mn = s - i; k = i; }
    }

    // 按家把精灵分桶（计数排序，避免 vector<vector> 的开销）
    vector<int> startIdx(n + 2, 0), cursor(n + 2, 0), bucket(n + 1, 0);
    for (int x = 1; x <= n; ++x) startIdx[x + 1] = startIdx[x] + d[x];
    for (int x = 1; x <= n; ++x) cursor[x] = startIdx[x];
    for (int i = 1; i <= n; ++i) bucket[cursor[A[i]]++] = elf[i];

    // 线性贪心：沿 k+1, k+2, ..., k 扫一遍
    multiset<int> ms;
    int ans = 0;
    for (int step = 0; step < n; ++step) {
        k = k % n + 1;
        for (int t = startIdx[k]; t < startIdx[k + 1]; ++t) ms.insert(bucket[t]);
        if (*ms.rbegin() <= gnome[k]) {
            ms.erase(ms.begin());            // 无人能胜：牺牲最弱者
        } else {
            ms.erase(ms.upper_bound(gnome[k]));  // 能胜者中取力量最小（严格大于）
            ++ans;
        }
    }
    printf("%d\n", ans);
    return 0;
}
