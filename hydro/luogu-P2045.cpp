#include <bits/stdc++.h>
using namespace std;

// Problem: n*n grid, go from (1,1) to (n,n) moving right/down K times.
// A cell's value is collected only on the first visit.
// Model: node splitting + min-cost max-flow, cost = -value on first use.

static const int MAXV = 5005;
static const int MAXE = 80005;

int headArr[MAXV], nxtE[MAXE], toE[MAXE], capE[MAXE], costE[MAXE];
int ecnt = 0;
int disArr[MAXV], preVertex[MAXV], preEdge[MAXV];
bool inQueue[MAXV];

static void addEdge(int u, int v, int cap, int w) {
    toE[ecnt] = v; capE[ecnt] = cap; costE[ecnt] = w;
    nxtE[ecnt] = headArr[u]; headArr[u] = ecnt++;
    toE[ecnt] = u; capE[ecnt] = 0; costE[ecnt] = -w;
    nxtE[ecnt] = headArr[v]; headArr[v] = ecnt++;
}

int main() {
    int n, K;
    if (scanf("%d %d", &n, &K) != 2) return 0;
    if (K == 0) {
        printf("0\n");
        return 0;
    }

    vector<int> val(n * n);
    for (int i = 0; i < n * n; i++) {
        if (scanf("%d", &val[i]) != 1) val[i] = 0;
    }

    memset(headArr, -1, sizeof(headArr));

    int vertexCount = 2 * n * n;      // in / out node per cell
    int S = vertexCount;
    int T = vertexCount + 1;
    int totalVertex = T + 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int id = i * n + j;
            int vIn = 2 * id;
            int vOut = 2 * id + 1;
            // First pass through the cell pays the value (negative cost).
            addEdge(vIn, vOut, 1, -val[id]);
            // Later passes through the same cell gain nothing.
            if (K >= 2) addEdge(vIn, vOut, K - 1, 0);
            if (j + 1 < n) addEdge(vOut, 2 * (id + 1), K, 0);
            if (i + 1 < n) addEdge(vOut, 2 * (id + n), K, 0);
        }
    }
    addEdge(S, 0, K, 0);
    addEdge(2 * (n * n - 1) + 1, T, K, 0);

    long long totalCost = 0;
    int flow = 0;
    while (flow < K) {
        for (int i = 0; i < totalVertex; i++) {
            disArr[i] = INT_MAX;
            preVertex[i] = -1;
            preEdge[i] = -1;
            inQueue[i] = false;
        }
        disArr[S] = 0;
        queue<int> q;
        q.push(S);
        inQueue[S] = true;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inQueue[u] = false;
            for (int e = headArr[u]; e != -1; e = nxtE[e]) {
                if (capE[e] <= 0) continue;
                int v = toE[e];
                if (disArr[u] == INT_MAX) continue;
                int nd = disArr[u] + costE[e];
                if (nd < disArr[v]) {
                    disArr[v] = nd;
                    preVertex[v] = u;
                    preEdge[v] = e;
                    if (!inQueue[v]) {
                        inQueue[v] = true;
                        q.push(v);
                    }
                }
            }
        }
        if (disArr[T] == INT_MAX) break;

        int push = K - flow;
        for (int v = T; v != S; v = preVertex[v]) {
            if (capE[preEdge[v]] < push) push = capE[preEdge[v]];
        }
        for (int v = T; v != S; v = preVertex[v]) {
            capE[preEdge[v]] -= push;
            capE[preEdge[v] ^ 1] += push;
        }
        flow += push;
        totalCost += (long long)push * disArr[T];
    }

    printf("%lld\n", -totalCost);
    return 0;
}
