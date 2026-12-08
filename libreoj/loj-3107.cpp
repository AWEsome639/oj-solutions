// Problem : LibreOJ #3107 (API id 3107) - TJOI2019 "Amusement Park"
// Model   : At every facility he visits he is forced to eat/drink one item:
//           type 1 = cola (+1), type 2 = burger (-1) to the balance
//           balance = (#cola eaten) - (#burger eaten).
//           He must keep |balance| <= k after EVERY meal, including the meal
//           taken at the start a and the meal taken at the destination b.
//           Walking edge (u,v) costs t, and while walking the balance is frozen.
// Query   : minimum total walking time from a to b, or -1 if impossible.
// Limits  : n <= 10000, m <= 100000, k <= 10, t <= 10000, T <= 10 (<= 2 big),
//           1000 ms / 128 MiB.
//
// Algorithm: layered-graph Dijkstra, layer = current balance in [-k, k].
//
// Correctness sketch:
// 1) A state (u, b) means: he is standing at facility u and has just finished
//    the mandatory meal there, with balance b. The future only depends on u and
//    b - the number of colas/burgers already eaten only matters through b -
//    so (u, b) is a sufficient state.
// 2) Leaving u through edge (u, v, t) he arrives at v, eats there at once, so
//    the next state is (v, b + delta[v]) with cost d + t. It is legal iff the
//    new balance still satisfies |b + delta[v]| <= k, which is exactly the
//    condition in the statement (checked after every meal).
// 3) The start state is (a, delta[a]) (he eats at a before moving), provided
//    |delta[a]| <= k; otherwise no legal walk exists and the answer is -1.
// 4) The goal is "arrive at b and eat there", i.e. any state (b, *) is final;
//    the answer is the minimum distance over all layers of b. If no state of b
//    is reached, output -1.
// 5) Every edge weight t is non-negative, hence Dijkstra on the layered graph
//    yields the exact minimum, and no state can be improved later.
//
// Complexity: O((n + m) * k * log(n * k)) time, O((n + m) * k) memory.
//             For the limits this is at most ~4.2e6 relaxations per big case.
#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

const ll INF = (1LL << 60);

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m, k;
        scanf("%d %d %d", &n, &m, &k);
        vector<int> delta(n + 1);
        for (int i = 1; i <= n; i++) {
            int x;
            scanf("%d", &x);
            delta[i] = (x == 1) ? 1 : -1;
        }
        vector<vector<pair<int, int> > > adj(n + 1);
        for (int i = 0; i < m; i++) {
            int p, q, t;
            scanf("%d %d %d", &p, &q, &t);
            adj[p].push_back(make_pair(q, t));
            adj[q].push_back(make_pair(p, t));
        }
        int a, b;
        scanf("%d %d", &a, &b);

        const int S = 2 * k + 1;                       // layers: -k .. k
        vector<ll> dist((size_t)(n + 1) * S, INF);
        // index of state (u, bal) is u * S + (bal + k)
        int startBal = delta[a];
        if (startBal < -k || startBal > k) {
            printf("-1\n");
            continue;
        }
        int startId = a * S + (startBal + k);
        dist[startId] = 0;
        priority_queue<pli, vector<pli>, greater<pli> > pq;
        pq.push(make_pair((ll)0, startId));
        while (!pq.empty()) {
            pli top = pq.top();
            pq.pop();
            ll du = top.first;
            int id = top.second;
            if (du != dist[id]) continue;              // stale entry
            int u = id / S;
            int bal = id % S - k;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int t = adj[u][i].second;
                int nb = bal + delta[v];
                if (nb < -k || nb > k) continue;       // illegal meal
                ll nd = du + (ll)t;
                int nid = v * S + (nb + k);
                if (nd < dist[nid]) {
                    dist[nid] = nd;
                    pq.push(make_pair(nd, nid));
                }
            }
        }
        ll ans = INF;
        for (int bal = -k; bal <= k; bal++) {
            ll cur = dist[b * S + (bal + k)];
            if (cur < ans) ans = cur;
        }
        if (ans >= INF) printf("-1\n");
        else printf("%lld\n", ans);
    }
    return 0;
}
