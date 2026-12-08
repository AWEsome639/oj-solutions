// UOJ #353 新年的代码   (函数式? 否 —— 附件只有 D1.in/D1.ans/ex_*.in|out，无 .h 无 grader ⇒ 标准 IO，自己写 main)
//
// 做法概要
// --------
// 把 R/G/B 编码成 Z_3 里的 0/1/2。一次操作作用在相邻两块 (c[i], c[i+1]) 上时：
//   同色同色 -> 两种不同新色 (x,x)->(y,z)，y+z = -x = 2x (mod 3)
//   异色     -> 两种相同新色 (a,b)->(x,x)，a+b = 2x (mod 3)
// 两种情形都保持 c[i]+c[i+1] (mod 3) 不变。于是对前缀和
//   P[0]=0, P[i] = P[i-1]+c[i] (mod 3)
// 而言：一次操作**恰好只改变 P[i] 一个值**（P[0]、P[n] 恒不变，故 P[n] 是全局不变量，
// 这也是 S 能否到 T 的判据）。问题化为：Z_3 序列 P[0..n]（两端锁死）上每次改一个内部
// P[i]，改动受三元组 (A,B,C)=(P[i-1],P[i],P[i+1]) 限制，求最小步数。
//
// 把两种操作展开即得“邻居固定时 B 一步能到什么”，只有四条：
//   A==C, B==A  (aaa)   -> B 可取另外两色任一      (对应 (x,x)->(y,z) 的两种排列)
//   A==C, B!=A  (aba)   -> B 只能变回 A
//   A!=C, B==t  (t=第三色, 三者全不同) -> B 可取 A 或 C
//   A!=C, B∈{A,C}       -> B 只能变成 t
// 由此邻居固定时任一目标 0/1/2 步必达；这就是 allowMask / distFix。
//
// DP：从左往右逐个把 P[i] 定成目标值，状态 (v,q) = 当前 P[i]=v、已在 i 上花 q 步。
// 允许在定 P[i] 之前先对 P[i+1] 预动若干步（此时 P[i] 仍为 v、P[i+2] 仍为原值，
// 转移可精确枚举），这正是样例 2 “先右后左” 所需要的能力。
// 该 DP 方向敏感，而操作与反转对称，故正反各跑一遍取 min（样例 3 正是反向更优：15 -> 14）。
//
// 复杂度 O(n)，常数小；n=5e5 实测见 uoj-353.md。
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int INF = 1000000000;

static inline int cval(char c) { return c == 'R' ? 0 : (c == 'G' ? 1 : 2); }

static int ALLOW[3][3][3];       // ALLOW[A][B][C] = B 一步可达新值 bitmask
static int DIST[3][3][3][3];     // DIST[A][B][C][T] = 邻居 A,C 固定时 B->T 最少步数

static void initTables() {
    for (int A = 0; A < 3; ++A)
        for (int B = 0; B < 3; ++B)
            for (int C = 0; C < 3; ++C) {
                int m;
                if (A == C) m = (B == A) ? ((1 << A) ^ 7) : (1 << A);
                else {
                    int t = (3 - A - C) % 3;                 // 第三色
                    m = (B == t) ? ((1 << A) | (1 << C)) : (1 << t);
                }
                ALLOW[A][B][C] = m;
            }
    for (int A = 0; A < 3; ++A)
        for (int B = 0; B < 3; ++B)
            for (int C = 0; C < 3; ++C)
                for (int T = 0; T < 3; ++T) {
                    // 3 状态图 BFS（距离必 <= 2）
                    int d[3] = { -1, -1, -1 }, qu[3], qh = 0, qt = 0;
                    d[B] = 0; qu[qt++] = B;
                    while (qh < qt) {
                        int u = qu[qh++];
                        int m = ALLOW[A][u][C];
                        for (int v = 0; v < 3; ++v)
                            if (((m >> v) & 1) && d[v] < 0) { d[v] = d[u] + 1; qu[qt++] = v; }
                    }
                    DIST[A][B][C][T] = d[T];
                }
}

// 单向 DP（含“定 P[i] 前先动 P[i+1]”的一步反向预动）
static int solvePass(const vector<int>& P, const vector<int>& Q, int n) {
    const int QCAP = 3;                       // 单点最多预动 3 步
    vector<vector<int> > dp(3, vector<int>(QCAP + 1, INF)), ndp;
    dp[P[1]][0] = 0;
    for (int i = 1; i <= n - 1; ++i) {
        ndp.assign(3, vector<int>(QCAP + 1, INF));
        const int A = Q[i - 1];                       // P[i-1] 已定为目标值
        const int D = P[i + 2 <= n ? i + 2 : n];      // P[i+2] 原值（阶段 i 内未动）
        const bool last = (i + 1 == n);               // P[n] 锁死，不可预动
        const int tgt = Q[i];
        for (int v = 0; v < 3; ++v) {
            for (int q = 0; q <= QCAP; ++q) {
                if (dp[v][q] >= INF) continue;
                int cur[3] = { 0, 0, 0 };
                cur[P[i + 1]] = 1;                    // 阶段 i 开始时 P[i+1] 仍为原值
                for (int qq = 0; ; ++qq) {
                    if (last && qq > 0) break;
                    const int dbase = dp[v][q] + qq;
                    if (dbase < INF) {
                        for (int c = 0; c < 3; ++c) {
                            if (!cur[c]) continue;
                            int d = DIST[A][v][c][tgt];
                            int tot = dbase + d;
                            int nq = last ? 0 : qq;
                            if (tot < ndp[c][nq]) ndp[c][nq] = tot;
                        }
                    }
                    if (qq >= QCAP) break;            // 本阶段最多再预动 QCAP 步
                    int nxt[3] = { 0, 0, 0 };
                    for (int c = 0; c < 3; ++c)
                        if (cur[c]) {
                            int m = ALLOW[v][c][D];
                            if (m & 1) nxt[0] = 1;
                            if (m & 2) nxt[1] = 1;
                            if (m & 4) nxt[2] = 1;
                        }
                    cur[0] = nxt[0]; cur[1] = nxt[1]; cur[2] = nxt[2];
                    if (!cur[0] && !cur[1] && !cur[2]) break;
                }
            }
        }
        dp = ndp;
    }
    int ans = INF;
    for (int v = 0; v < 3; ++v)
        for (int q = 0; q <= QCAP; ++q) ans = min(ans, dp[v][q]);
    return ans;
}

static int solveAll(int n, const char* s, const char* t) {
    if (n <= 1) return 0;
    vector<int> P(n + 1), Q(n + 1), Pr(n + 1), Qr(n + 1);
    P[0] = Q[0] = 0;
    for (int i = 1; i <= n; ++i) {
        P[i] = (P[i - 1] + cval(s[i - 1])) % 3;
        Q[i] = (Q[i - 1] + cval(t[i - 1])) % 3;
    }
    if (P[n] != Q[n]) return -1;                  // 不可达（题面保证不发生）
    for (int i = 0; i <= n; ++i) { Pr[i] = P[n - i]; Qr[i] = Q[n - i]; }   // 反转后同一问题
    return min(solvePass(P, Q, n), solvePass(Pr, Qr, n));
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<char> s(n + 2, 0), t(n + 2, 0);
    if (scanf("%s", s.data()) != 1) return 0;
    if (scanf("%s", t.data()) != 1) return 0;
    initTables();
    printf("%d\n", solveAll(n, s.data(), t.data()));
    return 0;
}
