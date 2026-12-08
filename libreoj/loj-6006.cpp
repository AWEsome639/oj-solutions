// LOJ 6006 "Network Flow 24" Test Bank
// Solution: max flow (Dinic). Pure ASCII.
//
// Model:
//   S -> type i      capacity need[i]   (exactly need[i] problems of type i)
//   type i -> problem j  capacity 1     (this problem can serve type i)
//   problem j -> T   capacity 1         (each problem used at most once)
//
// Correctness:
//   (=>) A valid paper with need[i] problems of each type i gives an integral
//        flow of value m = sum need[i]: push 1 unit S->i->j->T for every
//        chosen pair (i,j). Problem->T cap 1 is respected because a problem is
//        used at most once, and all capacities match.
//   (<=) An integral flow of value m saturates every S->i edge (their total
//        capacity is m), and every used problem->T edge carries 0 or 1. Since
//        each problem has capacity 1 to T, at most one type feeds it, so the
//        type->problem edges carrying flow describe a legal selection of
//        exactly need[i] distinct problems for each type i.
//   Max-flow integrality (all capacities are integers) makes the flow integral,
//   so maxflow == m  <=>  a valid paper exists.
//
//   Extraction: a type->problem edge of capacity 1 that has residual capacity 0
//   carries flow 1, i.e. that problem is assigned to that type.
//
// Complexity: Dinic, O(V^2 E) worst case; here V <= 1022, E <= 21020, and the
// flow value is at most 1000, so it runs far below the 1 s limit.

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int to, next, cap;
};

static const int MAXN = 2100;
static const int MAXE = 200000;

int head[MAXN], ecnt;
Edge edges[MAXE];
int level[MAXN], it[MAXN];
int que[MAXN];

void initGraph(int n) {
    memset(head, -1, sizeof(int) * n);
    ecnt = 0;
}

void addEdge(int u, int v, int c) {
    edges[ecnt].to = v;
    edges[ecnt].cap = c;
    edges[ecnt].next = head[u];
    head[u] = ecnt++;
    edges[ecnt].to = u;
    edges[ecnt].cap = 0;
    edges[ecnt].next = head[v];
    head[v] = ecnt++;
}

bool bfs(int s, int t, int n) {
    memset(level, -1, sizeof(int) * n);
    int qh = 0, qt = 0;
    level[s] = 0;
    que[qt++] = s;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = edges[e].next) {
            int v = edges[e].to;
            if (edges[e].cap > 0 && level[v] < 0) {
                level[v] = level[u] + 1;
                que[qt++] = v;
            }
        }
    }
    return level[t] >= 0;
}

int dfs(int u, int t, int f) {
    if (u == t) return f;
    for (int &e = it[u]; e != -1; e = edges[e].next) {
        int v = edges[e].to;
        if (edges[e].cap > 0 && level[v] == level[u] + 1) {
            int d = dfs(v, t, min(f, edges[e].cap));
            if (d > 0) {
                edges[e].cap -= d;
                edges[e ^ 1].cap += d;
                return d;
            }
        }
    }
    return 0;
}

int main() {
    int k, n;
    if (scanf("%d %d", &k, &n) != 2) return 0;

    int need[32];
    int m = 0;
    for (int i = 1; i <= k; i++) {
        scanf("%d", &need[i]);
        m += need[i];
    }

    int S = 0;
    int T = k + n + 1;
    int N = T + 1;
    initGraph(N);

    for (int i = 1; i <= k; i++) addEdge(S, i, need[i]);
    for (int j = 1; j <= n; j++) {
        int p;
        scanf("%d", &p);
        int pnode = k + j;
        addEdge(pnode, T, 1);
        for (int q = 0; q < p; q++) {
            int t;
            scanf("%d", &t);
            addEdge(t, pnode, 1);
        }
    }

    int flow = 0;
    while (bfs(S, T, N)) {
        memcpy(it, head, sizeof(int) * N);
        int f;
        while ((f = dfs(S, T, 1000000000)) > 0) flow += f;
    }

    if (flow != m) {
        printf("No Solution!\n");
        return 0;
    }

    vector<int> chosen[32];
    for (int i = 1; i <= k; i++) {
        // Reverse edges of S->i point to S (node 0), so only forward
        // type->problem edges survive the range filter below.
        for (int e = head[i]; e != -1; e = edges[e].next) {
            int v = edges[e].to;
            if (v >= k + 1 && v <= k + n && edges[e].cap == 0) {
                chosen[i].push_back(v - k);
            }
        }
        sort(chosen[i].begin(), chosen[i].end());
    }

    for (int i = 1; i <= k; i++) {
        printf("%d:", i);
        for (size_t j = 0; j < chosen[i].size(); j++) {
            printf(" %d", chosen[i][j]);
        }
        printf("\n");
    }
    return 0;
}
