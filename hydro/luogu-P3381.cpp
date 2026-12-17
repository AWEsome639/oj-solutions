#include <bits/stdc++.h>

using namespace std;

const int MAXN = 5005;
const int MAXE = 100005;

// adjacency list stored in arrays: to / next / residual cap / unit cost
struct Edge {
    int to, next, cap, cost;
} edges[MAXE * 2];

int head[MAXN], ecnt = 0;

void addEdge(int u, int v, int cap, int cost) {
    edges[ecnt].to = v; edges[ecnt].cap = cap; edges[ecnt].cost = cost; edges[ecnt].next = head[u]; head[u] = ecnt++;
    edges[ecnt].to = u; edges[ecnt].cap = 0; edges[ecnt].cost = -cost; edges[ecnt].next = head[v]; head[v] = ecnt++;
}

int n, m, s, t;
long long dist[MAXN];
int preEdge[MAXN];
bool inq[MAXN];

// SPFA on residual graph with SLF (small label first) optimization
bool spfa() {
    const long long INF = (long long)4e18;
    fill(dist, dist + n + 1, INF);
    memset(preEdge, -1, sizeof(int) * (n + 1));
    memset(inq, 0, sizeof(bool) * (n + 1));
    deque<int> q;
    dist[s] = 0;
    inq[s] = true;
    q.push_back(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        inq[u] = false;
        for (int i = head[u]; i != -1; i = edges[i].next) {
            if (edges[i].cap <= 0) continue;
            int v = edges[i].to;
            if (dist[u] + edges[i].cost < dist[v]) {
                dist[v] = dist[u] + edges[i].cost;
                preEdge[v] = i;
                if (!inq[v]) {
                    inq[v] = true;
                    if (!q.empty() && dist[v] < dist[q.front()]) q.push_front(v);
                    else q.push_back(v);
                }
            }
        }
    }
    return dist[t] < (long long)4e18;
}

int main() {
    scanf("%d %d %d %d", &n, &m, &s, &t);
    memset(head, -1, sizeof(int) * (n + 1));
    for (int i = 0; i < m; i++) {
        int u, v, w, c;
        scanf("%d %d %d %d", &u, &v, &w, &c);
        addEdge(u, v, w, c);
    }

    long long totalFlow = 0, totalCost = 0;
    while (spfa()) {
        long long push = (long long)4e18;
        for (int v = t; v != s; v = edges[preEdge[v] ^ 1].to) {
            if ((long long)edges[preEdge[v]].cap < push) push = (long long)edges[preEdge[v]].cap;
        }
        for (int v = t; v != s; v = edges[preEdge[v] ^ 1].to) {
            edges[preEdge[v]].cap -= (int)push;
            edges[preEdge[v] ^ 1].cap += (int)push;
        }
        totalFlow += push;
        totalCost += push * dist[t];
    }

    printf("%lld %lld\n", totalFlow, totalCost);
    return 0;
}
