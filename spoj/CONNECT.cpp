#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; tc++) {
        int n, m;
        if (!(cin >> n >> m)) break;
        vector<vector<pair<int,int>>> adj(n + 1);
        for (int i = 0; i < m; i++) {
            int a, b, l;
            cin >> a >> b >> l;
            if (a >= 1 && a <= n && b >= 1 && b <= n) adj[a].push_back({b, l});
        }
        int q;
        cin >> q;
        struct Query { int idx, d, k; };
        vector<vector<Query>> bySrc(n + 1);
        vector<int> maxK(n + 1, 0);
        vector<ll> answer(q, -1);
        for (int i = 0; i < q; i++) {
            int c, d, k;
            cin >> c >> d >> k;
            if (c >= 1 && c <= n && d >= 1 && d <= n) {
                bySrc[c].push_back({i, d, k});
                if (k > maxK[c]) maxK[c] = k;
            }
        }
        for (int s = 1; s <= n; s++) {
            int K = maxK[s];
            if (K <= 0) continue;
            vector<vector<ll>> got(n + 1);
            for (int v = 1; v <= n; v++) got[v].reserve(K);
            vector<multiset<ll>> keep(n + 1);
            typedef pair<ll,int> P;
            priority_queue<P, vector<P>, greater<P>> pq;
            for (auto &e : adj[s]) {
                int w = e.first, c = e.second;
                if ((int)keep[w].size() < K) {
                    keep[w].insert(c);
                    pq.push({(ll)c, w});
                }
            }
            int finalized = 0;
            while (!pq.empty()) {
                P cur = pq.top(); pq.pop();
                ll d = cur.first; int v = cur.second;
                if ((int)got[v].size() >= K) continue;
                auto it = keep[v].find(d);
                if (it == keep[v].end()) continue;
                keep[v].erase(it);
                got[v].push_back(d);
                finalized++;
                if (finalized >= n * K) break;
                for (auto &e : adj[v]) {
                    int w = e.first, c = e.second;
                    if ((int)got[w].size() >= K) continue;
                    ll nd = d + c;
                    auto &ms = keep[w];
                    if ((int)ms.size() < K) {
                        ms.insert(nd);
                        pq.push({nd, w});
                    } else {
                        auto itmax = prev(ms.end());
                        if (nd < *itmax) {
                            ms.erase(itmax);
                            ms.insert(nd);
                            pq.push({nd, w});
                        }
                    }
                }
            }
            for (auto &qu : bySrc[s]) {
                if (qu.k >= 1 && qu.k <= (int)got[qu.d].size())
                    answer[qu.idx] = got[qu.d][qu.k - 1];
                else answer[qu.idx] = -1;
            }
        }
        if (tc > 0) cout << "\n";
        for (int i = 0; i < q; i++) cout << answer[i] << "\n";
    }
    return 0;
}
