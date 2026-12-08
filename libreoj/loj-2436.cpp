// LOJ-2436 「SCOI2011」糖果
// 差分约束转最长路（边权只有 0/1）：
//   x=1: a==b      => a->b 0, b->a 0
//   x=2: a<b       => a->b 1
//   x=3: a>=b      => b->a 0
//   x=4: a>b       => b->a 1
//   x=5: a<=b      => a->b 0
//   每人至少 1 颗  => 所有点初值 1（等价超级源 0->i 权 1，0 无入边）
// 正环判定：同一 SCC 内若存在权 1 的边，则该 SCC 含正环 => -1。
// （环权 >= 0；含 1 边即正环；不含 1 边则所有环权为 0，无正环。）
// 再按 Kosaraju 缩点编号（源在前）做 DAG 最长路，答案 = sum(size * dist)。
// O(n+m)，不用 SPFA，避免链状数据被卡成 O(n^2)。
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static const int MAXN = 100005;
static const int MAXE = 200005;

static int head[MAXN], nxt[MAXE], to[MAXE], wt[MAXE], ec = 0;
static int headR[MAXN], nxtR[MAXE], toR[MAXE], ecR = 0;

static inline void addEdge(int u, int v, int w) {
    to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++;
    toR[ecR] = u; nxtR[ecR] = headR[v]; headR[v] = ecR++;
}

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;
static inline int readInt() {
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return 0;
        }
        if (ibuf[ipos] >= '0' && ibuf[ipos] <= '9') break;
        ++ipos;
    }
    int x = 0;
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

static int visited[MAXN], order[MAXN], comp[MAXN];
static int stkU[MAXN], cur[MAXN];

int main() {
    int n = readInt(), k = readInt();
    if (n <= 0) return 0;
    memset(head, -1, sizeof(int) * (n + 1));
    memset(headR, -1, sizeof(int) * (n + 1));
    for (int i = 0; i < k; ++i) {
        int x = readInt(), a = readInt(), b = readInt();
        if (x == 1) { addEdge(a, b, 0); addEdge(b, a, 0); }
        else if (x == 2) addEdge(a, b, 1);
        else if (x == 3) addEdge(b, a, 0);
        else if (x == 4) addEdge(b, a, 1);
        else addEdge(a, b, 0);
    }

    // ---- 第一遍：原图上迭代 DFS 求后序 ----
    memset(visited, 0, sizeof(int) * (n + 1));
    int ord = 0;
    for (int s = 1; s <= n; ++s) {
        if (visited[s]) continue;
        int top = 0;
        stkU[0] = s; cur[s] = head[s]; visited[s] = 1;
        while (top >= 0) {
            int u = stkU[top];
            int e = cur[u];
            while (e != -1 && visited[to[e]]) e = nxt[e];
            if (e == -1) {
                order[ord++] = u;
                --top;
            } else {
                cur[u] = nxt[e];
                int v = to[e];
                visited[v] = 1;
                stkU[++top] = v;
                cur[v] = head[v];
            }
        }
    }

    // ---- 第二遍：反图上按后序逆序 DFS，编号即缩点拓扑序（源在前）----
    int C = 0;
    memset(comp, -1, sizeof(int) * (n + 1));
    for (int i = ord - 1; i >= 0; --i) {
        int s = order[i];
        if (comp[s] != -1) continue;
        int top = 0;
        stkU[0] = s; comp[s] = C; cur[s] = headR[s];
        while (top >= 0) {
            int u = stkU[top];
            int e = cur[u];
            while (e != -1 && comp[toR[e]] != -1) e = nxtR[e];
            if (e == -1) {
                --top;
            } else {
                cur[u] = nxtR[e];
                int v = toR[e];
                comp[v] = C;
                stkU[++top] = v;
                cur[v] = headR[v];
            }
        }
        ++C;
    }

    // ---- 同 SCC 内权 1 的边 => 正环 ----
    for (int u = 1; u <= n; ++u) {
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (comp[v] == comp[u] && wt[e] == 1) {
                printf("-1\n");
                return 0;
            }
        }
    }

    vector<int> size(C, 0), dist(C, 1);
    vector<vector<int>> nodesOf(C);
    for (int v = 1; v <= n; ++v) { ++size[comp[v]]; nodesOf[comp[v]].push_back(v); }

    for (int c = 0; c < C; ++c) {
        int dc = dist[c];
        for (int idx = 0; idx < (int)nodesOf[c].size(); ++idx) {
            int u = nodesOf[c][idx];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                int cv = comp[v];
                if (cv != c && dist[cv] < dc + wt[e]) dist[cv] = dc + wt[e];
            }
        }
    }

    long long ans = 0;
    for (int c = 0; c < C; ++c) ans += (long long)size[c] * dist[c];
    printf("%lld\n", ans);
    return 0;
}
