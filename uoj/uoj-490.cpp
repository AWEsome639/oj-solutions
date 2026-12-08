// UOJ #490 【CSP-S 2019】树上的数
// 形态：附件只有 ex_tree1.in/.ans，无 .h + grader.cpp => 标准 IO，需要 main。
//
// 模型：
//   对每个结点 u, 其 d(u) 条相邻边有一个删除顺序 a_1<a_2<...<a_d。
//   1) 初始在 u 的数从 a_1 离开 u（此后才有别的数进来）。
//   2) 从 a_k 进来的数从 a_{k+1} 离开 u。
//   3) 最终留在 u 的就是从 a_d(最后一条) 进来的数。
//   故一个数的轨迹是由各点局部顺序唯一决定的简单路径：
//     s -> ... -> t，起点用 s 的 first、终点用 t 的 last、中间点用 next 指针。
//   每条相邻边对 (e_in -> e_out) 全局只被一个数用一次，所以各数的轨迹互不冲突。
//
// 贪心：按数字 1..n 依次放置，每个数放到能到达的最小结点 t，然后落实约束。
//   每个结点维护：相邻边 DSU（块 = 已确定的连续段，含 head/tail）、块数 nb、
//   指定的 first 边 F、指定的 last 边 L。可行性判据（局部）：
//     - F 必须是所在块的 head，且其块必须是"第一块"；L 必须是 tail 且"最后一块"；
//       只要不出现 (Bf == Bl && nb > 1) 就一定能排出完整顺序。
//     - 链 e_in->e_out 要求 e_in 是块尾、e_out 是块头、二者不同块，且 e_in != L、e_out != F。
//   树性质保证任意非环 path 合法，故对每个数只需一次 O(n) 的 DFS（路径在树上唯一）。
//
// 复杂度 O(n^2) 每组，n <= 2000, T <= 10。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 2005;
static const int MAXE = 2 * MAXN;   // 每个结点相邻边各占一个 slot

int n;
int pos0[MAXN];        // pos0[i] = 数字 i 初始所在结点
int ansN[MAXN];        // ansN[i] = 数字 i 最终所在结点

vector<int> adj[MAXN]; // adj[u] = 与 u 相邻的边编号
int eu[MAXE], ev[MAXE];
int lidU[MAXE], lidV[MAXE];  // 边 e 在两端点邻接表里的局部下标

int off_[MAXN];              // 结点 u 的 DSU slot 起始
int par_[MAXE], hd_[MAXE], tl_[MAXE];
int nb[MAXN];                // 结点 u 当前块数
int Fd[MAXN], Ld[MAXN];      // 指定 first / last 边的局部下标，-1 表示未指定

static inline int locIdx(int u, int e) {
    return (eu[e] == u) ? lidU[e] : lidV[e];
}

int find_(int x) {
    int r = x;
    while (par_[r] != r) r = par_[r];
    while (par_[x] != r) { int nx = par_[x]; par_[x] = r; x = nx; }
    return r;
}

// 把 e(k) 指定为 u 的 first
static inline bool tryFirst(int u, int k) {
    if (Fd[u] != -1) return false;
    int a = find_(off_[u] + k);
    if (hd_[a] != off_[u] + k) return false;          // 必须是块头
    if (Ld[u] != -1) {
        int b = find_(off_[u] + Ld[u]);
        if (a == b && nb[u] > 1) return false;        // 第一块 == 最后一块但还有别的块
    }
    return true;
}

// 把 e(k) 指定为 u 的 last
static inline bool tryLast(int u, int k) {
    if (Ld[u] != -1) return false;
    int a = find_(off_[u] + k);
    if (tl_[a] != off_[u] + k) return false;          // 必须是块尾
    if (Fd[u] != -1) {
        int b = find_(off_[u] + Fd[u]);
        if (a == b && nb[u] > 1) return false;
    }
    return true;
}

// 要求 next(kin) == kout（u 为中间点）
static inline bool tryLink(int u, int kin, int kout) {
    int s1 = off_[u] + kin, s2 = off_[u] + kout;
    int a = find_(s1), b = find_(s2);
    if (a == b) return false;                         // 同一块：该后继关系已被占用
    if (tl_[a] != s1) return false;                   // kin 必须是块尾
    if (hd_[b] != s2) return false;                   // kout 必须是块头
    if (Ld[u] == kin) return false;                   // last 后面不能再接
    if (Fd[u] == kout) return false;                  // first 前面不能再接
    if (Fd[u] != -1 && Ld[u] != -1) {
        int fa = find_(off_[u] + Fd[u]);
        int fb = find_(off_[u] + Ld[u]);
        bool sameAfter = (fa == fb) || ((fa == a && fb == b) || (fa == b && fb == a));
        if (sameAfter && nb[u] > 2) return false;     // 合并后块数>1 却要它同时当首块和末块
    }
    return true;
}

static inline void doLink(int u, int kin, int kout) {
    int a = find_(off_[u] + kin), b = find_(off_[u] + kout);
    par_[b] = a;
    tl_[a] = tl_[b];
    nb[u]--;
}

// ---------------- 每个数一次 DFS 找最小终点 ----------------
int dfsBest;

void dfs(int u, int ein) {   // ein: 到达 u 的边在 u 的局部下标；起点传 -1
    if (ein != -1) {
        if (u < dfsBest && tryLast(u, ein)) dfsBest = u;
    }
    int d = (int)adj[u].size();
    for (int i = 0; i < d; i++) {
        int e = adj[u][i];
        int k = locIdx(u, e);
        if (ein != -1 && k == ein) continue;
        bool ok;
        if (ein == -1) ok = tryFirst(u, k);
        else           ok = tryLink(u, ein, k);
        if (ok) {
            int w = (eu[e] == u) ? ev[e] : eu[e];
            dfs(w, locIdx(w, e));
        }
    }
}

int que_[MAXN], pv_[MAXN], pe_[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 1; i <= n; i++) scanf("%d", &pos0[i]);

        for (int i = 1; i <= n; i++) { adj[i].clear(); }
        for (int e = 0; e < n - 1; e++) {
            int x, y;
            scanf("%d %d", &x, &y);
            eu[e] = x; ev[e] = y;
            lidU[e] = (int)adj[x].size();
            lidV[e] = (int)adj[y].size();
            adj[x].push_back(e);
            adj[y].push_back(e);
        }

        int acc = 0;
        for (int u = 1; u <= n; u++) {
            off_[u] = acc;
            int d = (int)adj[u].size();
            for (int k = 0; k < d; k++) {
                par_[acc + k] = acc + k;
                hd_[acc + k] = acc + k;
                tl_[acc + k] = acc + k;
            }
            nb[u] = d;
            Fd[u] = -1;
            Ld[u] = -1;
            acc += d;
        }

        for (int v = 1; v <= n; v++) {
            int s = pos0[v];
            if ((int)adj[s].size() == 0) { ansN[v] = s; continue; }  // n == 1
            dfsBest = n + 1;
            dfs(s, -1);
            int t = dfsBest;

            // 路径 s -> t：BFS 求 parent（树上路径唯一）
            for (int i = 1; i <= n; i++) pv_[i] = 0;
            int qh = 0, qt = 0;
            que_[qt++] = s; pv_[s] = -1; pe_[s] = -1;
            while (qh < qt) {
                int u = que_[qh++];
                if (u == t) break;
                int d = (int)adj[u].size();
                for (int i = 0; i < d; i++) {
                    int e = adj[u][i];
                    int w = (eu[e] == u) ? ev[e] : eu[e];
                    if (pv_[w] == 0) {
                        pv_[w] = u;
                        pe_[w] = e;
                        que_[qt++] = w;
                    }
                }
            }

            // 落地约束
            ansN[v] = t;
            // 从 t 回溯出边序列
            int cur = t;
            int nodeSeq[MAXN], edgeSeq[MAXN], klen = 0;
            while (cur != s) {
                nodeSeq[klen] = cur;
                edgeSeq[klen] = pe_[cur];
                klen++;
                cur = pv_[cur];
            }
            // nodeSeq[klen-1] 是 s 的下一跳, edgeSeq[klen-1] 是 s 出发的第一条边
            // 起点 s: first = edgeSeq[klen-1] 在 s 的局部下标
            Fd[s] = locIdx(s, edgeSeq[klen - 1]);
            // nodeSeq[0]=t, nodeSeq[klen-1]=s 的下一跳; edgeSeq[m] 连接 nodeSeq[m] 与 nodeSeq[m+1]
            // 中间点 v_j (1<=j<=k-1) 对应 m=klen-1..1: 在 nodeSeq[m] 处 edgeSeq[m] -> edgeSeq[m-1]
            for (int m = klen - 1; m >= 1; m--) {
                int u = nodeSeq[m];
                int kin  = locIdx(u, edgeSeq[m]);
                int kout = locIdx(u, edgeSeq[m - 1]);
                doLink(u, kin, kout);
            }
            // 终点 t: last = edgeSeq[0]
            Ld[t] = locIdx(t, edgeSeq[0]);
        }

        for (int i = 1; i <= n; i++) {
            printf("%d", ansN[i]);
            putchar(i == n ? '\n' : ' ');
        }
    }
    return 0;
}
