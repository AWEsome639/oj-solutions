// LOJ 2152 「SCOI2005」王室联邦
// displayId = 2152, API id = 2152
// 题意：给一棵 n 个点的树和 B，把它划分成若干"省"：每省点数 ∈ [B,3B]，
//       每省指定一个省会（可在省外），要求省中任一点到省会路径上的中间点
//       （不含省会本身）都属于该省。输出 K / 每个点所属省 / 各省会。
//       无解输出 0。
//
// ==== 推导 ====
// 1) 必要性（下界）：每省至少 B 个点、整棵树共 n 个点 => K*B <= n；又每省至多 3B
//    个点 => n <= 3*B*K。所以 K ∈ [ceil(n/(3B)), floor(n/B)]，并且必须 n >= B。
//    约束保证 1 <= B <= n，因此 n >= B 恒成立 —— 也就是说永远不会无解，
//    代码里仍显式判断 B > n（约束外输入）输出 0，不做任何静默 clamp。
// 2) 构造（自底向上 DFS 树分块，即经典"王室联邦分块"）：
//    维护一个栈，按 DFS 后序把点压栈。进入点 u 时记栈深 bottom；每处理完 u 的
//    一个儿子 v，若栈中 (bottom, top] 这些点（全在 u 的子树内、且是 DFS 后序里
//    连续的一段）已 >= B 个，就以 u 为省会切出一个省，把它们全部弹栈。
//    所有儿子处理完后，把 u 自己压栈。整棵树 DFS 完，栈里剩下的点并入最后切出的
//    那个省（省会不变）。从未切出过省时（等价于 n == B），全部点成一个省，省会 1。
//
// ==== 正确性证明 ====
// (a) 每个点恰好属于一个省：只有在"切省"或"收尾"时才弹栈并染色，栈中元素不会被
//     重复染色；每个点入栈一次、出栈一次，故染色不重不漏。
// (b) 省会路径条件：切省发生在 u，弹掉的是 u 的若干儿子子树里的待处理点。
//     对其中任一点 c，c 到 u 的路径上任一点 x 都是 c 在 DFS 树上的祖先，x 在 c
//     之后、u 之前压栈，因此也在被弹掉的这段连续区间内 => x 与 c 同省；路径终点
//     u 是省会本身（题目允许省会不在省内）。收尾并入最后那个省时：最后切省发生在
//     u*，其栈深为 d；此后不再有切省，因此 u* 及其全部祖先都留在栈里（它们都在
//     深度 <= d 的位置，那一次切省只弹深度 > d 的点），而栈里任意两点的 LCA 也
//     在栈里（LCA 晚于二者压栈且没被弹掉）。于是任一残留点 c 到 u* 的路径 = c 上
//     行到 LCA 的一段（全在栈内）+ LCA 下行到 u* 的一段（都是 u* 的祖先，也全在
//     栈内），中间点全部同省，条件成立。
// (c) 规模条件：[B, 3B]。
//     * 切出的省：切之前栈中待处理点 < B（否则上一次儿子处理完就切了），本儿子
//       子树 DFS 返回时带上来 <= B 个点（返回前检查过 < B，加上它自己 <= B），
//       所以切出大小 ∈ [B, 2B-1]。
//     * 收尾并入：DFS 结束栈中点数 <= B（根的所有儿子处理完后 < B，再压根本身），
//       故最后那个省大小 <= (2B-1) + B = 3B-1 <= 3B。
//     * 单省情形 n == B，大小 n = B ∈ [B,3B]。
// (d) K 落在 (1) 给出的区间内，所以输出合法。
//
// ==== 复杂度 ====
// 每个点入栈、出栈各一次，每条边访问两次：时间 O(n)，空间 O(n)（栈 + 邻接表）。
// n <= 1000，递归深度 <= 1000，安全。
//
// 注意：本解法不使用任何位移；pop 用"计数式栈"（top = 元素个数），不会越界。

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1005;
static int n, B;
static vector<int> adj[MAXN];
static int stk[MAXN], top;      // stk[0..top-1] 为栈内元素
static int bel[MAXN];           // bel[i] = 点 i 所属省编号
static int cap_[MAXN];          // cap_[k] = 第 k 省的省会
static int cnt;                 // 已切出的省数

static void dfs(int u, int fa) {
    int bottom = top;                       // 进入 u 前的栈深
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (v == fa) continue;
        dfs(v, u);
        if (top - bottom >= B) {            // 自 u 往下已攒够一个省
            cap_[++cnt] = u;                // 省会取 u（u 可以不在省内）
            while (top > bottom) bel[stk[--top]] = cnt;
        }
    }
    stk[top++] = u;                         // 后序压栈
}

int main() {
    if (scanf("%d %d", &n, &B) != 2) return 0;
    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    // 约束是 1 <= B <= n；若输入越界，按题意诚实输出 0，而不是硬凑一个非法方案。
    if (B < 1 || B > n) { printf("0\n"); return 0; }

    dfs(1, 0);

    if (cnt == 0) {
        // 一次都没切：说明 n == B（根的所有儿子处理完都 < B），全部并成一个省。
        cnt = 1;
        cap_[cnt] = 1;
        while (top > 0) bel[stk[--top]] = cnt;
    } else {
        // 剩余点（含根，个数 <= B）并入最后一个省，大小 <= 3B-1。
        while (top > 0) bel[stk[--top]] = cnt;
    }

    printf("%d\n", cnt);
    for (int i = 1; i <= n; ++i) printf("%d%c", bel[i], i == n ? '\n' : ' ');
    for (int k = 1; k <= cnt; ++k) printf("%d%c", cap_[k], k == cnt ? '\n' : ' ');
    return 0;
}
