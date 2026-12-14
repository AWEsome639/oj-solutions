#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int n;
long long a[MAXN];
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN];
long long cap[2 * MAXN];
int edgeCnt = 0;

int parent[MAXN];
long long parCap[MAXN];
int order[MAXN], orderLen = 0;
long long load[MAXN];
int stk[MAXN], stkTop = 0;

void addEdge(int x, int y, long long b) {
    to[edgeCnt] = y;
    cap[edgeCnt] = b;
    nxt[edgeCnt] = head[x];
    head[x] = edgeCnt++;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        head[i] = -1;
    }
    for (int i = 1; i < n; i++) {
        int x, y;
        long long b;
        scanf("%d %d %lld", &x, &y, &b);
        addEdge(x, y, b);
        addEdge(y, x, b);
    }

    parent[1] = 0;
    parCap[1] = 0;
    stk[stkTop++] = 1;
    while (stkTop > 0) {
        int u = stk[--stkTop];
        order[orderLen++] = u;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == parent[u]) continue;
            parent[v] = u;
            parCap[v] = cap[e];
            stk[stkTop++] = v;
        }
    }

    long long exits = 0;
    for (int idx = orderLen - 1; idx >= 0; idx--) {
        int u = order[idx];
        load[u] = a[u];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (parent[v] != u) continue;
            if (load[v] <= cap[e]) {
                load[u] += load[v];
            } else {
                exits++;
            }
        }
        if (u != 1 && load[u] > parCap[u]) {
            exits++;
            load[u] = 0;
        }
    }

    printf("%lld\n", exits);
    return 0;
}
// Time: O(n), Memory: O(n)
