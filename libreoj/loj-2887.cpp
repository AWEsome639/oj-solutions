// LOJ #2887 [APIO2015] Jakarta Skyscrapers
// 0-1 BFS with sqrt decomposition on the jump power.
//
// Model
// -----
// The message always travels with a carrier doge. At any building the message
// can be handed to a doge standing there for free; a doge never moves unless
// it carries the message, so the only doges present at a building are those
// whose initial building is there, plus the current carrier. Hence the basic
// state is (building b, carrier power p).
//
// Split by p, B = floor(sqrt(N)):
//
//  * p <= B (small powers).  The same power can be carried to any building, so
//    we materialise one node (p,b) per building and one jump is an edge of
//    weight 1 between (p,b) and (p,b+-p).  O(N*B) nodes.
//
//  * p >  B (big powers).  Such a carrier can only be picked up at its initial
//    building, and it walks the chain b0, b0+-p, b0+-2p, ...; we give every
//    doge of this kind its own chain of nodes (one per reachable building,
//    at most N/p+1 <= B+1 of them).  Sum over doges is O(M*B).
//
// Handing the message over is a 0-weight edge:
//    building b  ->  (p,b)   for every doge of power p initially at b,
//    (p,b)       ->  building b.
// All other edges have weight 1, so a 0-1 BFS (deque, 0-edges push front,
// 1-edges push back) settles every node at its true distance.
//
// Correctness
// -----------
// (1) Any legal route is a path of this graph: while a doge carries the
//     message it can only make +-p jumps, and it may hand the message over
//     exactly at the building it currently stands on, which is the 0-edge
//     building <-> state.  (2) Any graph path is a legal route: consecutive
//     unit edges along one doge's chain are exactly its jumps, and a 0-edge is
//     the free handoff.  (3) The small-state layer contains every building for
//     p <= B, and a big doge is usable only from its own start, which is where
//     its chain is entered; hence no state is missing.  (4) All weights are 0
//     or 1, so the 0-1 BFS visits nodes in nondecreasing distance and the
//     first settled distance is the minimum number of jumps.
//
// Answer: distance of building B_1 (doge 1 gets the message there), -1 if it
// stays unreachable.
//
// Complexity: O((N + M)*sqrt(N)) nodes and edges, O(N*sqrt(N) + M*sqrt(N))
// memory; N, M <= 30000.

#include <cstdio>
#include <cmath>
#include <vector>
#include <deque>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> B(M), P(M);
    for (int i = 0; i < M; ++i) {
        if (scanf("%d %d", &B[i], &P[i]) != 2) return 0;
    }

    const int s = B[0], t = B[1];
    if (s == t) {
        printf("0\n");
        return 0;
    }

    int Bnd = (int)sqrt((double)N);
    while ((Bnd + 1) * (Bnd + 1) <= N) ++Bnd;
    while (Bnd > 0 && Bnd * Bnd > N) --Bnd;
    if (Bnd < 1) Bnd = 1;

    // Doge list per building: (power, doge index), one per distinct power
    // (two doges with the same power at the same building are interchangeable).
    // Doges with P_i >= N can never jump and are useless.
    vector<vector<pair<int, int> > > dogs(N);
    for (int i = 0; i < M; ++i) {
        if (P[i] < N) dogs[B[i]].push_back(make_pair(P[i], i));
    }
    for (int b = 0; b < N; ++b) {
        sort(dogs[b].begin(), dogs[b].end());
        vector<pair<int, int> >::iterator it =
            unique(dogs[b].begin(), dogs[b].end(),
                   [](const pair<int, int>& x, const pair<int, int>& y) {
                       return x.first == y.first;
                   });
        dogs[b].erase(it, dogs[b].end());
    }

    // Chains for big-powered doges.
    vector<int> lbase(M, -1), lsz(M, 0), lq(M, 0);
    vector<int> sortedBase, sortedDog;
    int L = 0;
    for (int i = 0; i < M; ++i) {
        int p = P[i];
        if (p <= Bnd || p >= N) continue;
        int b0 = B[i];
        int q = b0 / p;
        int sz = q + (N - 1 - b0) / p + 1;
        lbase[i] = L;
        lsz[i] = sz;
        lq[i] = q;
        sortedBase.push_back(L);
        sortedDog.push_back(i);
        L += sz;
    }

    // Node layout: [0,N) buildings, [N, N+Bnd*N) small states (p-1)*N+b,
    // [N+Bnd*N, N+Bnd*N+L) big-power chain nodes.
    const int SBase = N;
    const int LBase = N + Bnd * N;
    vector<int> D((size_t)LBase + (size_t)L, -1);

    deque<int> dq;
    D[s] = 0;
    dq.push_front(s);

    while (!dq.empty()) {
        int id = dq.front();
        dq.pop_front();
        int d = D[id];

        if (id < N) {
            // A building: every doge initially here can take the message now.
            int b = id;
            for (size_t j = 0; j < dogs[b].size(); ++j) {
                int p = dogs[b][j].first;
                int i = dogs[b][j].second;
                if (p <= Bnd) {
                    int st = SBase + (p - 1) * N + b;
                    if (D[st] < 0 || D[st] > d) {
                        D[st] = d;
                        dq.push_front(st);
                    }
                } else {
                    int lid = LBase + lbase[i] + lq[i];
                    if (D[lid] < 0 || D[lid] > d) {
                        D[lid] = d;
                        dq.push_front(lid);
                    }
                }
            }
        } else if (id < LBase) {
            // A small-power carrier at building b: hand over, or jump once.
            int st = id - SBase;
            int p = st / N + 1;
            int b = st % N;
            if (D[b] < 0 || D[b] > d) {
                D[b] = d;
                dq.push_front(b);
            }
            for (int dir = -1; dir <= 1; dir += 2) {
                int nb = b + dir * p;
                if (nb < 0 || nb >= N) continue;
                int ns = SBase + (p - 1) * N + nb;
                if (D[ns] < 0 || D[ns] > d + 1) {
                    D[ns] = d + 1;
                    dq.push_back(ns);
                }
            }
        } else {
            // A big-power chain node: hand over, or move one more step.
            int lid = id - LBase;
            int pos = (int)(upper_bound(sortedBase.begin(), sortedBase.end(),
                                        lid) - sortedBase.begin()) - 1;
            int i = sortedDog[pos];
            int k = lid - sortedBase[pos];
            int p = P[i], b0 = B[i], q = lq[i];
            int b = b0 + (k - q) * p;
            if (D[b] < 0 || D[b] > d) {
                D[b] = d;
                dq.push_front(b);
            }
            if (k > 0) {
                int nl = LBase + lid - 1;
                if (D[nl] < 0 || D[nl] > d + 1) {
                    D[nl] = d + 1;
                    dq.push_back(nl);
                }
            }
            if (k + 1 < lsz[i]) {
                int nl = LBase + lid + 1;
                if (D[nl] < 0 || D[nl] > d + 1) {
                    D[nl] = d + 1;
                    dq.push_back(nl);
                }
            }
        }
    }

    printf("%d\n", D[t]);
    return 0;
}
