// LibreOJ #10173 「一本通 5.4 练习 2」炮兵阵地
// NOI 2001 | 状态压缩 DP | C++14
//
// ============ 一、攻击几何 -> 合法性判据（自己推，不套板子） ============
// 一炮位于 (r,c)，攻击：同行 c-2..c+2，同列 r-2..r+2（十字，各跨 2 格）。
// 两炮 (r1,c1) 与 (r2,c2) 互不攻击，按行差分类：
//
//   ① 同行 Δr = 0  : 必须 |Δc| >= 3
//   ② 行差 1 或 2  : 必须 Δc != 0（同一列就会被竖着打到）
//   ③ 行差 >= 3    : 互不影响（攻击范围只够到 2 行）
//
// 由 ① 得「单行模式」的内蕴约束：
//        p & (p<<1) == 0  且  p & (p<<2) == 0
//   （前者禁列距 1，后者禁列距 2；两条合取即列距 >= 3）
// 由 ② 得跨行约束：行距 <= 2 的两行模式必须按位与为 0。
// 由 ③ 得状态只需记「最近两行」——第 i-3 行及更早的炮永远打不到第 i 行。
//
// ============ 二、状态设计 ============
// f[b][c] = 处理完当前第 r 行后，第 r 行用模式 b、第 r-1 行用模式 c 的最大炮数。
// （r 这一维滚动掉；b、c 是模式编号，仅取单行合法模式）
//
// 转移（新行 r+1 用模式 a）：
//   g[a][b] = popcount(a) + max{ f[b][c] : a&b == 0, a&c == 0 }
//   其中 a 还必须能放在第 r+1 行：a & 山地掩码 == 0（H 格不可放炮）
//   说明：b 与 c 的按位与为 0 已在写入 f 时保证，不再重复判定。
//
// 初值：虚拟第 -1 行、第 -2 行都是空模式 0 → f[0][0] = 0
// 答案：max over a,b f[a][b]
//
// ============ 三、复杂度 ============
// P = 单行合法模式数。列内距 >= 3 的模式数满足 f(n)=f(n-1)+f(n-3)（斐波那契族）:
//   M:  1  2  3  4  5  6  7  8  9  10
//   P:  2  3  4  6  9 13 19 28 41  60
// 时间 O(N * P^3) = 100 * 60^3 ≈ 2.2e7，空间 O(P^2) ≈ 3600 个 int。
//
// ============ 四、位宽（硬规矩 10） ============
// 题面给 M <= 10，故 p < 2^10 = 1024，p<<1、p<<2 最大 4092，全部远小于 2^31；
// 本解法没有任何 b >= 32 的移位，int>>b 的 UB 风险不存在（这是核对结论，不是假设）。
// 若将来放宽到 M > 31 必须整体换 long long/uint64_t 并改移位宽度。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    if (N <= 0 || M <= 0) return 0;

    // 山地掩码：bit c = 1 表示第 c 列为 H（不可放炮）
    vector<int> mountain(N, 0);
    string line;
    for (int i = 0; i < N; ++i) {
        cin >> line;
        int m = 0;
        int lim = (int)line.size() < M ? (int)line.size() : M;  // 只防越界，不改语义
        for (int c = 0; c < lim; ++c)
            if (line[c] == 'H') m |= (1 << c);
        mountain[i] = m;
    }

    // 枚举单行合法模式（行内两炮列距 >= 3）
    const int FULL = 1 << M;  // M <= 10 -> 1024
    vector<int> pat, pc;
    for (int p = 0; p < FULL; ++p) {
        if ((p & (p << 1)) != 0) continue;  // 禁列距 1
        if ((p & (p << 2)) != 0) continue;  // 禁列距 2
        pat.push_back(p);
        pc.push_back(__builtin_popcount((unsigned)p));
    }
    const int P = (int)pat.size();

    // 每行可用的模式编号（只保留不踩 H 的）
    vector<vector<int> > allowed(N);
    for (int i = 0; i < N; ++i) {
        for (int id = 0; id < P; ++id) {
            if ((pat[id] & mountain[i]) == 0) allowed[i].push_back(id);
        }
    }

    // 兼容表：两模式在同列无重叠
    vector<vector<char> > ok(P, vector<char>(P, 0));
    for (int a = 0; a < P; ++a)
        for (int b = 0; b < P; ++b)
            ok[a][b] = ((pat[a] & pat[b]) == 0) ? (char)1 : (char)0;

    const int NEG = INT_MIN / 4;
    vector<vector<int> > f(P, vector<int>(P, NEG)), g(P, vector<int>(P, NEG));

    int zeroId = 0;
    for (int id = 0; id < P; ++id)
        if (pat[id] == 0) { zeroId = id; break; }
    f[zeroId][zeroId] = 0;  // 虚拟第 -1、-2 行均为空

    for (int i = 0; i < N; ++i) {
        for (int a = 0; a < P; ++a) fill(g[a].begin(), g[a].end(), NEG);
        const vector<int>& al = allowed[i];
        for (int b = 0; b < P; ++b) {
            for (int c = 0; c < P; ++c) {
                const int cur = f[b][c];
                if (cur == NEG) continue;
                for (size_t t = 0; t < al.size(); ++t) {
                    const int a = al[t];
                    if (!ok[a][b]) continue;  // 行距 1：列不能撞
                    if (!ok[a][c]) continue;  // 行距 2：列不能撞
                    const int v = cur + pc[a];
                    if (v > g[a][b]) g[a][b] = v;
                }
            }
        }
        f.swap(g);
    }

    int ans = 0;
    for (int a = 0; a < P; ++a)
        for (int b = 0; b < P; ++b)
            if (f[a][b] > ans) ans = f[a][b];
    cout << ans << '\n';
    return 0;
}
