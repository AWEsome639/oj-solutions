#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;

int n;
int s[MAXN];
int orig[MAXN];
vector<int> rev[MAXN];
bool cycle[MAXN];
bool peeled[MAXN];

long long dp0[MAXN], dp1[MAXN];
int comp[MAXN];
vector<vector<int>> cyc;

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &s[i]);
        orig[s[i]]++;
        rev[s[i]].push_back(i);
    }

    // peel non-cycle nodes
    vector<int> deg(n + 1, 0);
    for (int i = 1; i <= n; i++) deg[i] = orig[i];
    queue<int> q;
    for (int i = 1; i <= n; i++) if (deg[i] == 0) q.push(i);
    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        peeled[u] = true;
        order.push_back(u);
        int p = s[u];
        if (--deg[p] == 0) q.push(p);
    }
    for (int i = 1; i <= n; i++) cycle[i] = !peeled[i];

    for (int i = 1; i <= n; i++) { dp0[i] = 0; dp1[i] = 1; }
    // tree DP, leaves first
    for (int u : order) {
        int p = s[u];
        dp1[p] += dp0[u];
        dp0[p] += max(dp0[u], dp1[u]);
    }

    // collect cycles, assign component
    vector<int> compOfCycle(n + 1, -1);
    int cid = 0;
    for (int i = 1; i <= n; i++) {
        if (cycle[i] && compOfCycle[i] == -1) {
            vector<int> c;
            int u = i;
            while (compOfCycle[u] == -1) {
                compOfCycle[u] = cid;
                c.push_back(u);
                u = s[u];
            }
            cyc.push_back(c);
            cid++;
        }
    }

    // assign component id to tree nodes via reverse BFS from cycle
    for (int i = 1; i <= n; i++) comp[i] = -1;
    queue<int> cb;
    for (int i = 1; i <= n; i++) if (cycle[i]) { comp[i] = compOfCycle[i]; cb.push(i); }
    while (!cb.empty()) {
        int u = cb.front(); cb.pop();
        for (int v : rev[u]) {
            if (comp[v] == -1) {
                comp[v] = comp[u];
                cb.push(v);
            }
        }
    }

    vector<long long> sz(cid, 0), zero(cid, 0);
    vector<bool> hasTree(cid, false);
    for (int i = 1; i <= n; i++) {
        int c = comp[i];
        sz[c]++;
        if (orig[i] == 0) zero[c]++;
        if (!cycle[i]) hasTree[c] = true;
    }

    long long maxDeath = 0;
    for (int c = 0; c < cid; c++) {
        if (!hasTree[c]) maxDeath += max(1LL, sz[c] - 1);
        else maxDeath += sz[c] - zero[c];
    }

    long long mis = 0;
    for (int c = 0; c < cid; c++) {
        vector<int> &C = cyc[c];
        int len = (int)C.size();
        if (len == 1) {
            mis += max(dp0[C[0]], dp1[C[0]]);
            continue;
        }
        // case A: first not selected
        long long p0 = dp0[C[0]], p1 = -1e18;
        for (int k = 1; k < len; k++) {
            long long n0 = max(p0, p1) + dp0[C[k]];
            long long n1 = p0 + dp1[C[k]];
            p0 = n0; p1 = n1;
        }
        long long caseA = max(p0, p1);
        // case B: first selected, last not selected
        p0 = -1e18; p1 = dp1[C[0]];
        for (int k = 1; k < len; k++) {
            long long n0 = max(p0, p1) + dp0[C[k]];
            long long n1 = p0 + dp1[C[k]];
            p0 = n0; p1 = n1;
        }
        long long caseB = p0;
        mis += max(caseA, caseB);
    }

    long long minDeath = n - mis;
    printf("%lld %lld\n", minDeath, maxDeath);
    return 0;
}
// Time: O(n), Memory: O(n)
