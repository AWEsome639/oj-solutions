#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> w(n + 1);
    vector<int> hate(n + 1), indeg(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> w[i] >> hate[i];
        indeg[hate[i]]++;
    }
    vector<long long> dp0(n + 1, 0), dp1(n + 1, 0);
    for (int i = 1; i <= n; i++) dp1[i] = w[i];
    vector<int> q;
    q.reserve(n);
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push_back(i);
    for (size_t head = 0; head < q.size(); head++) {
        int u = q[head];
        int v = hate[u];
        dp0[v] += max(dp0[u], dp1[u]);
        dp1[v] += dp0[u];
        indeg[v]--;
        if (indeg[v] == 0) q.push_back(v);
    }
    vector<char> vis(n + 1, 0);
    long long total = 0;
    const long long NEG = -(1LL << 60);
    for (int i = 1; i <= n; i++) {
        if (indeg[i] > 0 && !vis[i]) {
            vector<int> cyc;
            int cur = i;
            while (!vis[cur]) {
                vis[cur] = 1;
                cyc.push_back(cur);
                cur = hate[cur];
            }
            int k = (int)cyc.size();
            // case A: cyc[0] not selected
            long long a = dp0[cyc[0]], b = NEG;
            for (int j = 1; j < k; j++) {
                int u = cyc[j];
                long long na = max(a, b) + dp0[u];
                long long nb = (a <= NEG / 2 ? NEG : a + dp1[u]);
                a = na; b = nb;
            }
            long long bestA = max(a, b);
            // case B: cyc[0] selected
            a = NEG; b = dp1[cyc[0]];
            for (int j = 1; j < k; j++) {
                int u = cyc[j];
                long long na = max(a, b) + dp0[u];
                long long nb = (a <= NEG / 2 ? NEG : a + dp1[u]);
                a = na; b = nb;
            }
            long long bestB = a;
            total += max(bestA, bestB);
        }
    }
    cout << total << "\n";
    return 0;
}
