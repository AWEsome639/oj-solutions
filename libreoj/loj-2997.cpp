#include <cstdio>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

/* Flipping [L,R] is an edge of weight R-L+1 between positions L-1 and R:
   it toggles exactly the two "card equals its predecessor" parities.
   Initially four odd positions exist: A, A+B, A+B+C, A+B+C+D, so we need
   the cheapest pairing of them, i.e. a minimum T-join. Try the three
   pairings, using one Dijkstra from each odd position. */
static const long long INF = (long long)4e18;

int main() {
    int A[5];
    for (int i = 0; i < 5; ++i) scanf("%d", &A[i]);
    int S = A[0] + A[1] + A[2] + A[3] + A[4];
    int N;
    scanf("%d", &N);

    vector<int> eu(N), ev(N), ew(N);
    int ec = 0;
    for (int i = 0; i < N; ++i) {
        int L, R;
        scanf("%d %d", &L, &R);
        int u = L - 1, v = R, w = R - L + 1;
        eu[i] = u; ev[i] = v; ew[i] = w;
    }
    /* adjacency list: each operation becomes one undirected edge */
    vector<int> to(2 * N), wgt(2 * N), adjNext(2 * N), start(S + 1, -1);
    for (int i = 0; i < N; ++i) {
        to[ec] = ev[i]; wgt[ec] = ew[i]; adjNext[ec] = start[eu[i]]; start[eu[i]] = ec++;
        to[ec] = eu[i]; wgt[ec] = ew[i]; adjNext[ec] = start[ev[i]]; start[ev[i]] = ec++;
    }

    int term[4] = { A[0], A[0] + A[1], A[0] + A[1] + A[2],
                    A[0] + A[1] + A[2] + A[3] };

    long long dist[4][4];
    for (int s = 0; s < 4; ++s) {
        vector<long long> d(S + 1, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int> >,
                       greater<pair<long long, int> > > pq;
        d[term[s]] = 0;
        pq.push(make_pair(0LL, term[s]));
        while (!pq.empty()) {
            pair<long long, int> cur = pq.top(); pq.pop();
            if (cur.first != d[cur.second]) continue;
            for (int e = start[cur.second]; e != -1; e = adjNext[e]) {
                long long nd = cur.first + wgt[e];
                if (nd < d[to[e]]) {
                    d[to[e]] = nd;
                    pq.push(make_pair(nd, to[e]));
                }
            }
        }
        for (int t = 0; t < 4; ++t) dist[s][t] = d[term[t]];
    }

    long long ans = INF;
    int pairing[6][2] = {{0, 1}, {2, 3}, {0, 2}, {1, 3}, {0, 3}, {1, 2}};
    for (int k = 0; k < 3; ++k) {
        long long a = dist[pairing[k * 2][0]][pairing[k * 2][1]];
        long long b = dist[pairing[k * 2 + 1][0]][pairing[k * 2 + 1][1]];
        if (a >= INF || b >= INF) continue;
        if (a + b < ans) ans = a + b;
    }
    printf("%lld\n", ans >= INF ? -1LL : ans);
    return 0;
}
