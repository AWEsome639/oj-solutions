#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 1000000000LL;

int N, D, U, Q;
vector<ll> H;
vector<set<pair<ll,int>>> adj;

struct Query { int x, y, v, id; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> D >> U >> Q;
    H.resize(N);
    for (int i = 0; i < N; i++) cin >> H[i];
    adj.assign(N, set<pair<ll,int>>());
    vector<pair<int,int>> edges(U);
    for (int i = 0; i < U; i++) cin >> edges[i].first >> edges[i].second;
    vector<Query> qs(Q);
    for (int i = 0; i < Q; i++) {
        cin >> qs[i].x >> qs[i].y >> qs[i].v;
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [](const Query &a, const Query &b) { return a.v < b.v; });

    vector<ll> ans(Q, INF);
    int ep = 0;
    for (const Query &q : qs) {
        while (ep < q.v) {
            int a = edges[ep].first, b = edges[ep].second;
            pair<ll,int> ka = make_pair(H[a], a), kb = make_pair(H[b], b);
            auto ita = adj[b].find(ka);
            if (ita != adj[b].end()) {
                adj[b].erase(ita);
                adj[a].erase(kb);
            } else {
                adj[b].insert(ka);
                adj[a].insert(kb);
            }
            ep++;
        }
        int x = q.x, y = q.y;
        if (adj[x].empty() || adj[y].empty()) { ans[q.id] = INF; continue; }
        // intersection check
        bool shared = false;
        if (adj[x].size() <= adj[y].size()) {
            for (const auto &p : adj[x]) {
                if (adj[y].count(p)) { shared = true; break; }
            }
        } else {
            for (const auto &p : adj[y]) {
                if (adj[x].count(p)) { shared = true; break; }
            }
        }
        if (shared) { ans[q.id] = 0; continue; }
        ll best = LLONG_MAX;
        auto ia = adj[x].begin(), ib = adj[y].begin();
        pair<ll,int> lastA, lastB;
        bool hasA = false, hasB = false;
        while (ia != adj[x].end() || ib != adj[y].end()) {
            bool takeA;
            if (ia == adj[x].end()) takeA = false;
            else if (ib == adj[y].end()) takeA = true;
            else takeA = ia->first <= ib->first;
            if (takeA) {
                if (hasB) best = min(best, ia->first - lastB.first);
                lastA = *ia; hasA = true; ++ia;
            } else {
                if (hasA) best = min(best, ib->first - lastA.first);
                lastB = *ib; hasB = true; ++ib;
            }
        }
        ans[q.id] = best;
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << '\n';
    return 0;
}
// Time: O((U + Q*D) log D), Memory: O(N + U + Q)
