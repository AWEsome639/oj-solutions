#include <bits/stdc++.h>
using namespace std;

// DP on the tree.
// For every node u and every count j of devices inside its subtree we keep 4 values
// indexed by (a, b):
//   a = 1 if a device is placed at u itself
//   b = 1 if u is already monitored by a device placed at one of its children
// The device at u does NOT monitor u, so u still has to be monitored either by a
// child (b = 1) or by its parent (known only when the parent is merged).
// A child v is monitored iff b_v = 1, or the parent u holds a device.

static const int MOD = 1000000007;
static const unsigned long long BIG = 4000000000000000000ULL;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    int m = 2 * (n - 1);
    if (m < 1) m = 1;
    vector<int> head(n, -1), nxt(m), to(m);
    int ec = 0;
    for (int i = 0; i + 1 < n; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u;
        --v;
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }

    // Build a BFS order and the parent array without recursion.
    vector<int> par(n, -1), order;
    order.reserve(n);
    par[0] = 0;
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (par[v] == -1) {
                par[v] = u;
                order.push_back(v);
            }
        }
    }

    vector<vector<int> > dp(n);
    vector<int> cap(n, 0);          // current max device count stored for a node
    vector<unsigned long long> scratch((k + 1) * 4 + 4);
    vector<long long> S0(k + 1), S1(k + 1), SS(k + 1);
    vector<long long> A0(k + 1), A1(k + 1), AS(k + 1);

    // Reverse BFS order = a valid post order, so children are finished first.
    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx];
        vector<int> cur(8, 0);
        cur[0] = 1;        // j = 0, a = 0, b = 0
        cur[4 + 2] = 1;    // j = 1, a = 1, b = 0
        int su = 1;

        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (par[v] != u) continue;

            const vector<int>& dv = dp[v];
            int sv = cap[v];
            int ns = su + sv;
            if (ns > k) ns = k;
            int lim = (ns + 1) * 4;
            fill(scratch.begin(), scratch.begin() + lim, 0ULL);

            // Child sums grouped by whether the child holds a device, so that the
            // new b flag of u (b_u | a_v) can be handled without inner branching.
            for (int j = 0; j <= sv; j++) {
                int b = j * 4;
                long long c00 = dv[b], c01 = dv[b + 1], c10 = dv[b + 2], c11 = dv[b + 3];
                S0[j] = c01;                       // a_v = 0, b_v = 1
                S1[j] = c11;                       // a_v = 1, b_v = 1
                SS[j] = (c01 + c11) % MOD;
                A0[j] = (c00 + c01) % MOD;         // a_v = 0, any b_v
                A1[j] = (c10 + c11) % MOD;         // a_v = 1, any b_v
                AS[j] = (A0[j] + A1[j]) % MOD;
            }

            for (int j1 = 0; j1 <= su; j1++) {
                int b1 = j1 * 4;
                long long u00 = cur[b1], u01 = cur[b1 + 1], u10 = cur[b1 + 2], u11 = cur[b1 + 3];
                if (u00 == 0 && u01 == 0 && u10 == 0 && u11 == 0) continue;
                int jm = sv;
                if (j1 + jm > k) jm = k - j1;
                int nb = j1 * 4;
                for (int j2 = 0; j2 <= jm; j2++, nb += 4) {
                    if (u00) {
                        // u holds no device: the child must be monitored by its own children
                        scratch[nb] += (unsigned long long)u00 * S0[j2];
                        if (scratch[nb] >= BIG) scratch[nb] %= MOD;
                        scratch[nb + 1] += (unsigned long long)u00 * S1[j2];
                        if (scratch[nb + 1] >= BIG) scratch[nb + 1] %= MOD;
                    }
                    if (u01) {
                        scratch[nb + 1] += (unsigned long long)u01 * SS[j2];
                        if (scratch[nb + 1] >= BIG) scratch[nb + 1] %= MOD;
                    }
                    if (u10) {
                        scratch[nb + 2] += (unsigned long long)u10 * A0[j2];
                        if (scratch[nb + 2] >= BIG) scratch[nb + 2] %= MOD;
                        scratch[nb + 3] += (unsigned long long)u10 * A1[j2];
                        if (scratch[nb + 3] >= BIG) scratch[nb + 3] %= MOD;
                    }
                    if (u11) {
                        scratch[nb + 3] += (unsigned long long)u11 * AS[j2];
                        if (scratch[nb + 3] >= BIG) scratch[nb + 3] %= MOD;
                    }
                }
            }

            vector<int> nc(lim);
            for (int t = 0; t < lim; t++) nc[t] = (int)(scratch[t] % MOD);
            cur.swap(nc);
            su = ns;
            vector<int>().swap(dp[v]);   // release the child's memory at once
        }

        dp[u].swap(cur);
        cap[u] = su;
    }

    long long ans = 0;
    if (cap[0] >= k) {
        ans = dp[0][k * 4 + 1];      // root without device, monitored by a child
        ans += dp[0][k * 4 + 3];     // root with device, monitored by a child
        ans %= MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
