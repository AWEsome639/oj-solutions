#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> P;
vector<vector<pair<int,long long>>> adj;
vector<int> parity;
vector<long long> beta;
vector<bool> vis;

long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

int main() {
    scanf("%d %d", &n, &m);
    P.resize(n + 1);
    adj.resize(n + 1);
    parity.assign(n + 1, 0);
    beta.assign(n + 1, 0);
    vis.assign(n + 1, false);
    for (int i = 1; i <= n; i++) scanf("%lld", &P[i]);
    for (int i = 0; i < m; i++) {
        int u, v; long long b;
        scanf("%d %d %lld", &u, &v, &b);
        adj[u].push_back({v, b});
        adj[v].push_back({u, b});
    }
    long long totalP = 0;
    for (int i = 1; i <= n; i++) totalP += P[i];

    long long globalLo = LLONG_MIN, globalHi = LLONG_MAX;
    long long fixedT = LLONG_MIN; bool fixed = false;

    for (int s = 1; s <= n; s++) {
        if (vis[s]) continue;
        queue<int> q;
        q.push(s); vis[s] = true; parity[s] = 0; beta[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : adj[u]) {
                int v = e.first; long long b = e.second;
                long long val = b - beta[u];
                if (!vis[v]) {
                    vis[v] = true;
                    parity[v] = parity[u] ^ 1;
                    beta[v] = val;
                    q.push(v);
                } else {
                    if (parity[v] == parity[u]) {
                        // odd cycle: t + beta[u] + t + beta[v] = b  => 2t = b - beta[u]-beta[v]
                        long long num = b - beta[u] - beta[v];
                        if (num % 2 != 0) { printf("NIE\n"); return 0; }
                        long long t = num / 2;
                        if (!fixed) { fixed = true; fixedT = t; }
                        else if (fixedT != t) { printf("NIE\n"); return 0; }
                    }
                }
            }
        }
    }

    // per-vertex bounds on t
    for (int u = 1; u <= n; u++) {
        long long lo, hi;
        if (parity[u] == 0) {
            // q = t + beta[u] in [0,P[u]]
            lo = -beta[u];
            hi = P[u] - beta[u];
        } else {
            // q = beta[u] - t in [0,P[u]]
            lo = beta[u] - P[u];
            hi = beta[u];
        }
        if (lo > hi) { printf("NIE\n"); return 0; }
        globalLo = max(globalLo, lo);
        globalHi = min(globalHi, hi);
    }

    if (fixed) {
        if (fixedT < globalLo || fixedT > globalHi) { printf("NIE\n"); return 0; }
        long long sumQ = 0;
        for (int u = 1; u <= n; u++) {
            long long q = (parity[u] == 0) ? fixedT + beta[u] : beta[u] - fixedT;
            sumQ += q;
        }
        long long dec = totalP - sumQ;
        printf("%lld %lld\n", dec, dec);
        return 0;
    }

    if (globalLo > globalHi) { printf("NIE\n"); return 0; }

    long long sumConst = 0, sideEven = 0, sideOdd = 0;
    for (int u = 1; u <= n; u++) {
        if (parity[u] == 0) { sumConst += beta[u]; sideEven++; }
        else { sumConst += beta[u]; sideOdd++; }
    }
    // sumQ = sideEven*t + sideOdd*(beta-t) = (sideEven-sideOdd)t + sumConst
    long long coef = sideEven - sideOdd;
    auto sumQAt = [&](long long t) { return sumConst + coef * t; };
    long long minSumQ = min(sumQAt(globalLo), sumQAt(globalHi));
    long long maxSumQ = max(sumQAt(globalLo), sumQAt(globalHi));
    printf("%lld %lld\n", totalP - maxSumQ, totalP - minSumQ);
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
