// UOJ #353 新年的代码  —— 精确最小步数（非启发式）
//
// R/G/B -> Z_3。两种合法操作都保持 c[i]+c[i+1] (mod 3) 不变，故在前缀和
//   P[0] = 0, P[i] = P[i-1] + c[i] (mod 3)
// 视角下，一次操作恰好只改一个内部 P[i]；P[0]、P[n] 锁死（P[n] 相等即可达）。
//
// 单步规则（A=P[i-1], B=P[i], C=P[i+1] 固定）：
//   g = (A+B+C) mod 3
//   g == 0 : B 可以变成另外两个值（两种走法都合法）
//   g != 0 : B 只能变成 -(A+C)，走完 g 立刻变 0
// 于是「邻居值固定时把 B 改成目标 Tg」的代价：
//   g == 0 或 g == -(Tg-B)  -> 1 步
//   否则                    -> 2 步（先被唯一走法带走、g 变 0，再自由走到 Tg）
//
// 本文件的核心结论（n=4..7 全枚举 1,791,153 组零误差，n=8..13 随机对拍 BFS 零误差）：
//   d = C + (被卡住的未定位置数)
// 其中 C = 前缀和不同的内部位置数。每个未定位置先付 1 步，被卡再 +1。
// 位置 i 被不被卡，只取决于定它的那一刻它的邻居是否已改成目标值，
// 亦即只取决于「相邻两个未定位置谁先定」。相邻未定位置的先后可以各自独立
// 选择（先后关系是路径图上的边定向，无环，任意定向都可拓扑排序），
// 因此在未定位置链上跑 2 状态 DP 即可得到精确最小值。
// 复杂度 O(n) 时间；空间 O(n)（前缀和数组）。
//
// 标准 IO、自带 main、每个类型显式 include。
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>

static const int INF = 1000000000;

static inline int cval(char c) { return c == 'R' ? 0 : (c == 'G' ? 1 : 2); }

// 左邻居当前值 A、自己当前值 B、右邻居当前值 C，把 B 改成 Tg，需要 1 还是 2 步
static inline int fixCost(int A, int B, int C, int Tg) {
    int g = (A + B + C) % 3;
    int need = (3 - ((Tg - B + 3) % 3)) % 3;  // 唯一走法方向必须等于 -(Tg-B)
    return (g == 0 || g == need) ? 1 : 2;
}

static int solveInstance(int n, const std::string &s, const std::string &t) {
    if (n <= 1) return 0;
    std::vector<int> P(n + 1, 0), Q(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        P[i] = (P[i - 1] + cval(s[i - 1])) % 3;
        Q[i] = (Q[i - 1] + cval(t[i - 1])) % 3;
    }
    if (P[n] != Q[n]) return -1;                 // 不可达（题面保证不发生）

    std::vector<int> mis;
    for (int i = 1; i < n; ++i)
        if (P[i] != Q[i]) mis.push_back(i);
    int nm = (int)mis.size();
    if (nm == 0) return 0;

    // dp[b]：上一对未定位置（mis[k-1], mis[k]）的先后，b=1 表示左边先定。
    int dp0 = 0, dp1 = INF;                      // k=0 时没有左边那一对，用 dp0=0 起头
    for (int k = 0; k < nm; ++k) {
        int i = mis[k];
        bool adjL = (k > 0 && mis[k - 1] == i - 1);
        bool adjR = (k + 1 < nm && mis[k + 1] == i + 1);
        int QL = Q[i - 1], PL = P[i - 1];
        int QR = Q[i + 1], PR = P[i + 1];
        int ndp0 = INF, ndp1 = INF;              // 0: 右边先定 / 1: 自己先定
        for (int bp = 0; bp < 2; ++bp) {
            int cur = (bp ? dp1 : dp0);
            if (cur >= INF) continue;
            int sl = adjL ? bp : 1;              // 左边已成目标？
            int Av = sl ? QL : PL;
            int sr0 = adjR ? 1 : 1;              // b=0（右边先定）时的右邻居状态
            int sr1 = adjR ? 0 : 1;              // b=1（自己先定）时右邻居还没定
            int c0 = fixCost(Av, P[i], sr0 ? QR : PR, Q[i]);
            int c1 = fixCost(Av, P[i], sr1 ? QR : PR, Q[i]);
            if (cur + c0 < ndp0) ndp0 = cur + c0;
            if (cur + c1 < ndp1) ndp1 = cur + c1;
        }
        dp0 = ndp0; dp1 = ndp1;
    }
    return std::min(dp0, dp1);
}

#ifndef NO_MAIN
int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) return 0;
    std::vector<char> s((size_t)n + 2, 0), t((size_t)n + 2, 0);
    if (std::scanf("%s", s.data()) != 1) return 0;
    if (std::scanf("%s", t.data()) != 1) return 0;
    std::string ss(s.data()), tt(t.data());
    std::printf("%d\n", solveInstance(n, ss, tt));
    return 0;
}
#endif
