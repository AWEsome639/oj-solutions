#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, cap;
    long long cost;
    int rev;
};

vector<vector<Edge> > g;
vector<int> cookOf, roundOf;
vector<long long> tcost;
int n, m, totalP, T;

void addEdge(int u, int v, int cap, long long cost) {
    Edge a = {v, cap, cost, (int)g[v].size()};
    Edge b = {u, 0, -cost, (int)g[u].size()};
    g[u].push_back(a);
    g[v].push_back(b);
}

int nodeCnt;
void addSlot(int j, int r) {
    int v = nodeCnt++;
    cookOf[v] = j;
    roundOf[v] = r;
    for (int i = 1; i <= n; i++) {
        addEdge(i, v, 1, (long long)r * tcost[(i - 1) * m + (j - 1)]);
    }
    addEdge(v, T, 1, 0);
}

bool spfa(vector<long long>& dist, vector<int>& prevNode, vector<int>& prevEdge) {
    int N = (int)g.size();
    dist.assign(N, LLONG_MAX);
    prevNode.assign(N, -1);
    prevEdge.assign(N, -1);
    vector<char> inq(N, 0);
    queue<int> q;
    dist[0] = 0;
    q.push(0); inq[0] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop(); inq[u] = 0;
        for (int i = 0; i < (int)g[u].size(); i++) {
            Edge& e = g[u][i];
            if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                dist[e.to] = dist[u] + e.cost;
                prevNode[e.to] = u;
                prevEdge[e.to] = i;
                if (!inq[e.to]) { q.push(e.to); inq[e.to] = 1; }
            }
        }
    }
    return dist[T] != LLONG_MAX;
}

int main() {
    scanf("%d %d", &n, &m);
    vector<int> p(n + 1);
    totalP = 0;
    for (int i = 1; i <= n; i++) { scanf("%d", &p[i]); totalP += p[i]; }
    tcost.resize(n * m);
    for (int i = 0; i < n * m; i++) scanf("%lld", &tcost[i]);

    int maxNodes = n + totalP + m + 5;
    g.resize(maxNodes);
    T = maxNodes - 1;
    nodeCnt = n + 1;
    cookOf.resize(maxNodes, -1);
    roundOf.resize(maxNodes, 0);

    for (int i = 1; i <= n; i++) addEdge(0, i, p[i], 0);
    for (int j = 1; j <= m; j++) addSlot(j, 1);

    long long cost = 0;
    int totalFlow = 0;
    vector<long long> dist;
    vector<int> prevNode, prevEdge;
    while (spfa(dist, prevNode, prevEdge)) {
        int flow = totalP;
        for (int v = T; v != 0; v = prevNode[v]) {
            int u = prevNode[v];
            flow = min(flow, g[u][prevEdge[v]].cap);
        }
        if (flow <= 0) break;
        totalFlow += flow;
        int slotNode = -1;
        for (int v = T; v != 0; v = prevNode[v]) {
            int u = prevNode[v];
            Edge& e = g[u][prevEdge[v]];
            e.cap -= flow;
            g[v][e.rev].cap += flow;
            cost += (long long)flow * e.cost;
            if (v == T) slotNode = u;
        }
        if (slotNode != -1) {
            int j = cookOf[slotNode];
            int r = roundOf[slotNode];
            if (r < totalP) addSlot(j, r + 1);
        }
        if (totalFlow >= totalP) break;
    }
    printf("%lld\n", cost);
    return 0;
}
// Time: O(p*E*V), Memory: O(n*p + n*m)
