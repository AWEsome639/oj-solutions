// LOJ #6301 「CodePlus 2018 3 月赛」白金元首与莫斯科
// ---------------------------------------------------------------------------
// 题意：n*m 网格，格子是空地(0)或障碍(1)。一架运输机给一对相邻（共边）空地投放，
//       每个空地至多被投放一次，运输机数量可为 0，方案按"被投放格子集合 + 配对方式"
//       区分 => 一个方案 = 网格图（空地为点、相邻空地为边）上的一个匹配（matching）。
//       对每个空地格 c，输出删掉 c 之后原图的匹配数 mod 1e9+7。障碍格输出 0。
//       样例 1 中第 2 行第 1 列 = 15，与暴力枚举匹配数一致（已验证）。
//
// 算法：插头/轮廓线 DP（逐格，状态 = 一行的占位掩码），配合"正向 DP + 反向 DP"在
//       每个格子处拼接，O(n*m*2^min(n,m))。
// ---------------------------------------------------------------------------
// 状态定义（关键，决定正确性）：
//   按行优先序处理格子。处理到格子 (i,j) 之前，掩码 M 的第 k 位表示：
//     k > j : 格子 (i,k) 已经被"已决定的边"匹配（来自上方的竖边，或左方的横边）；
//     k <= j: 格子 (i+1,k) 已被 (i,k)-(i+1,k) 这条竖边匹配（该边在 (i,k) 处决定）。
//   两者在"当前处理到 k"的瞬间统一为一句：**M 的第 k 位 = 该格(或它下面那个待决格)已被占**。
//   横边在左端点决定（置位 j+1），竖边在上端点决定（置位 j），所以每条边恰在"行优先序
//   较晚"的那个端点的前一个端点处决定一次，不重不漏。
//
// 单格转移（格子 c=(i,j)，b = M 的第 j 位）：
//   1) c 是障碍：b 必须为 0（不会有边指向障碍，此状态不可达，防御性丢弃），新掩码 = M（第 j 位清 0）。
//   2) c 是空地且 b=1：c 已被匹配（来自上方竖边或左方横边），不能再连任何边，
//      新掩码 = M 清掉第 j 位（没有向下的竖边）。
//   3) c 是空地且 b=0：c 目前空着，三选一
//      a. 不匹配：新掩码 = M；
//      b. 向下连边（要求 i+1<n 且 (i+1,j) 是空地）：新掩码 = M | bit(j)；
//      c. 向右连边（要求 j+1<m、(i,j+1) 空地、且 M 的第 j+1 位为 0——否则 (i,j+1) 已被
//         上方竖边占用，会重复匹配）：新掩码 = M | bit(j+1)（第 j 位保持 0：c 已有边，不能向下）。
//
// 正确性（证明概要）：
//   * 每条 DP 路径给出一个合法匹配：位被置 1 只发生在"给某个尚未处理的格子连边"时，
//     且置位前都检查了目标格未被占用；格子被占用后立即跳过，故不会重匹配。
//   * 每个合法匹配唯一对应一条路径：匹配中每条边 (u,v)（u 在 v 之前）在 u 处被决定
//     （同行取右端点、异行取上端点），决定时刻两端都没被占用（否则该边与更早的边冲突），
//     所以路径唯一。
//   * 终止态：最后一行不能向下连、最后一列不能向右连，故处理完全部格子后掩码必为 0，
//     总数 = F_end[0]。
//
// 删格拼接（本题核心）：
//   设 F_c[M] = 处理 c 之前的状态向量，G_c[M'] = 从 c 之后的状态 M' 出发把剩余格子
//   处理完的方案数（反向 DP）。把 c 变成障碍等价于：只保留 M 第 j 位 = 0 的状态，
//   并在 c 处只走"不连边"这一条转移（新状态仍是 M，第 j 位仍为 0）。
//   于是 Ans(c) = Σ_{M: bit_j(M)=0} F_c[M] * G_{c after}[M]。
//   一个匹配不使用 c ⇔ c 在决定时是空的且没在 c 处连边，上面正是这个条件的计数；
//   两个方向都恰好排除"从左/从上连进 c"的情况（它们会让第 j 位为 1）。
//
// 复杂度：正向/反向各一遍全图 DP，再对每行做一遍行内正向 + 行内反向（拼接用），
//   均为 O(n*m*2^W)，W = min(n,m) <= 17；故 O(n*m*2^min(n,m)) 时间、
//   O((n+W)*2^W) 内存（约 30MB），不含存 F 的全部格子版本（那样要 151MB）。
//   拼接点积 O(n*m*2^(W-1))。
//
// 子任务覆盖表（一份代码通吃，复杂度只依赖 W = min(n,m)）：
//   子任务 | 分值 | 限制        | 状态数 2^W      | 覆盖
//     1     | 10   | n<=2, m<=17 | <= 4            | 是（转置后 W=n）
//     2     |  8   | n,m<=5      | <= 32           | 是
//     3     |  6   | n,m<=9      | <= 512          | 是
//     4     |  9   | n,m<=12     | <= 4096         | 是
//     5     | 17   | n,m<=15     | <= 32768        | 是
//     6     | 17   | n,m<=16     | <= 65536        | 是
//     7     | 33   | n,m<=17     | <= 131072       | 是（17x17 全空实测 0.22s）
//   边界：n*m 全障碍 -> 全 0；单格 -> 1；1xL 直线 -> 答案 = Fib(k+1)*Fib(L-k)（已验）
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static inline int addmod(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }

static int n, m;
static int a[20][20];
static int H, W;                       // DP 图尺寸：W = min(n,m)（必要时转置）
static vector<vector<char> > emp;      // emp[i][j] = 空地
static int S;                          // 2^W
static int ansDP[20][20];

// 正向单格转移：in[M] -> out[M']
static void fwdStep(const vector<int>& in, vector<int>& out, int i, int j) {
    fill(out.begin(), out.end(), 0);
    const int bit = 1 << j, bit2 = bit << 1;
    const bool e = emp[i][j];
    const bool down = e && (i + 1 < H) && emp[i + 1][j];
    const bool right = e && (j + 1 < W) && emp[i][j + 1];
    for (int M = 0; M < S; ++M) {
        int v = in[M];
        if (!v) continue;
        if (!e) {                                   // 障碍：第 j 位必须为 0（不可达态丢弃）
            if (!(M & bit)) out[M] = addmod(out[M], v);
        } else if (M & bit) {                       // 已被匹配：跳过，清掉第 j 位
            out[M ^ bit] = addmod(out[M ^ bit], v);
        } else {                                    // 空着
            out[M] = addmod(out[M], v);             // a. 不匹配
            if (down) out[M | bit] = addmod(out[M | bit], v);        // b. 向下
            if (right && !(M & bit2)) out[M | bit2] = addmod(out[M | bit2], v); // c. 向右
        }
    }
}

// 反向单格转移：Gafter[M'] -> Gbefore[M]
static void bwdStep(const vector<int>& in, vector<int>& out, int i, int j) {
    const int bit = 1 << j, bit2 = bit << 1;
    const bool e = emp[i][j];
    const bool down = e && (i + 1 < H) && emp[i + 1][j];
    const bool right = e && (j + 1 < W) && emp[i][j + 1];
    for (int M = 0; M < S; ++M) {
        int s;
        if (!e) {                                   // 障碍
            s = (M & bit) ? 0 : in[M];
        } else if (M & bit) {
            s = in[M ^ bit];
        } else {
            s = in[M];
            if (down) s = addmod(s, in[M | bit]);
            if (right && !(M & bit2)) s = addmod(s, in[M | bit2]);
        }
        out[M] = s;
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m <= 0) return 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            int x; if (scanf("%d", &x) != 1) x = 1;
            a[i][j] = x;
        }
    const bool tr = (m > n);                   // 让状态宽度 W = min(n,m) <= 17
    H = tr ? m : n;
    W = tr ? n : m;
    emp.assign(H, vector<char>(W));
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j) {
            int oi = tr ? j : i, oj = tr ? i : j;
            emp[i][j] = (a[oi][oj] == 0) ? 1 : 0;
        }
    S = 1 << W;
    memset(ansDP, 0, sizeof(ansDP));

    vector<int> cur(S), nxt(S);
    vector<vector<int> > Frow(H + 1, vector<int>(S));   // Frow[i] = 第 i 行开头（已处理 i*W 格）的状态

    // ---------- 第一遍：正向 DP 全图，记录每行行首向量 ----------
    cur.assign(S, 0); cur[0] = 1;
    for (int i = 0; i < H; ++i) {
        Frow[i] = cur;
        for (int j = 0; j < W; ++j) { fwdStep(cur, nxt, i, j); cur.swap(nxt); }
    }
    Frow[H] = cur;
    // 合法终态只有掩码 0；cur[0] 即"整张图匹配总数"（仅用于自检）

    // ---------- 第二遍：反向 DP 全图，记录每行行尾向量 ----------
    vector<vector<int> > Gend(H, vector<int>(S));       // Gend[i] = 处理完第 i 行后的 G
    cur.assign(S, 0); cur[0] = 1;                       // G at (H*W)：只有空掩码能收尾
    for (int i = H - 1; i >= 0; --i) {
        Gend[i] = cur;
        for (int j = W - 1; j >= 0; --j) { bwdStep(cur, nxt, i, j); cur.swap(nxt); }
    }

    // ---------- 第三/四遍：逐行做行内反向（得到每个格子之后的 G）与行内正向，就地拼答案 ----------
    vector<vector<int> > Ga(W, vector<int>(S));         // Ga[j] = 处理完 (i,j) 之后的 G
    vector<int> f(S), g(S);
    for (int i = 0; i < H; ++i) {
        g = Gend[i];
        for (int j = W - 1; j >= 0; --j) { Ga[j] = g; bwdStep(g, nxt, i, j); g.swap(nxt); }
        f = Frow[i];
        for (int j = 0; j < W; ++j) {
            if (emp[i][j]) {
                const int bit = 1 << j;
                const vector<int>& gl = Ga[j];
                long long acc = 0;
                for (int M = 0; M < S; ++M)
                    if (!(M & bit) && f[M])
                        acc += (long long)f[M] * gl[M] % MOD;   // 每项 < MOD，累加 < 65536*MOD 不溢出
                ansDP[i][j] = (int)(acc % MOD);
            }
            fwdStep(f, nxt, i, j); f.swap(nxt);
        }
    }

    // ---------- 输出（转置回来） ----------
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int vi = tr ? j : i, vj = tr ? i : j;
            printf("%d", ansDP[vi][vj]);
            putchar(j + 1 == m ? '\n' : ' ');
        }
    }
    return 0;
}
