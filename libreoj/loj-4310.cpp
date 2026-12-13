#include <bits/stdc++.h>
using namespace std;

struct Pair { long long cnt, cost; };

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, k; cin >> n >> k;
    vector<vector<pair<int,long long>>> ch(n+1);
    for (int i = 2; i <= n; ++i) {
        int p; long long w; cin >> p >> w;
        ch[p].push_back({i, w});
    }
    vector<Pair> A(n+1), B(n+1);
    for (int u = n; u >= 1; --u) {
        Pair base{0,0};
        struct G { long long dc, ds; };
        vector<G> gains;
        for (auto &e : ch[u]) {
            int v = e.first; long long w = e.second;
            base.cnt += A[v].cnt;
            base.cost += A[v].cost;
            long long dc = 1 + B[v].cnt - A[v].cnt;
            long long ds = w + B[v].cost - A[v].cost;
            if (dc > 0 || (dc == 0 && ds < 0)) gains.push_back({dc, ds});
        }
        sort(gains.begin(), gains.end(), [](const G &x, const G &y){
            if (x.dc != y.dc) return x.dc > y.dc;
            return x.ds < y.ds;
        });
        Pair acc{0,0};
        int takeA = min((int)gains.size(), k);
        for (int t = 0; t < takeA; ++t) { acc.cnt += gains[t].dc; acc.cost += gains[t].ds; }
        A[u] = {base.cnt + acc.cnt, base.cost + acc.cost};
        Pair accB{0,0};
        int takeB = min((int)gains.size(), k-1);
        for (int t = 0; t < takeB; ++t) { accB.cnt += gains[t].dc; accB.cost += gains[t].ds; }
        B[u] = {base.cnt + accB.cnt, base.cost + accB.cost};
    }
    cout << A[1].cnt << ' ' << A[1].cost << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
