#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<int> total(n + 2), pairs(n + 2), bc(n + 2);
    vector<int> stNode, stPar, stDep;
    stNode.reserve(n + 2); stPar.reserve(n + 2); stDep.reserve(n + 2);
    ll ans = 0;
    for (int center = 1; center <= n; center++) {
        fill(total.begin(), total.end(), 0);
        fill(pairs.begin(), pairs.end(), 0);
        for (int nb : adj[center]) {
            stNode.clear(); stPar.clear(); stDep.clear();
            vector<int> touched;
            stNode.push_back(nb); stPar.push_back(center); stDep.push_back(1);
            while (!stNode.empty()) {
                int u = stNode.back(); stNode.pop_back();
                int p = stPar.back(); stPar.pop_back();
                int d = stDep.back(); stDep.pop_back();
                if (bc[d] == 0) touched.push_back(d);
                bc[d]++;
                for (int v : adj[u]) {
                    if (v == p) continue;
                    stNode.push_back(v); stPar.push_back(u); stDep.push_back(d + 1);
                }
            }
            for (int d : touched) {
                int c = bc[d];
                ans += (ll)pairs[d] * c;
                pairs[d] += total[d] * c;
                total[d] += c;
                bc[d] = 0;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
