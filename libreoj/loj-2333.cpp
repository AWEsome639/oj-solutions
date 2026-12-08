// LOJ 2333 "JOI 2017 Final - Semiexpress"
// (semiexpress stops at S_1..S_M and at K-M freely chosen extra stations)
//
// Model
//   Stations 1..N on a line, moves only to the right.
//   slow  : every segment costs A (stops everywhere)
//   express: every segment costs B, stops only at S_1..S_M
//   semi  : every segment costs C, must stop at every S_i and exactly K-M
//           other stations.
//   B < C < A, S_1 = 1, S_M = N.
//   Count stations (except 1) reachable from 1 within T minutes.
//
// Key facts
//  (1) The earliest arrival at S_i is exactly (S_i - 1) * B.
//      Express stops there, costs B per unit, and B is the smallest speed,
//      so it is achievable and a lower bound for every route.
//  (2) Segments [S_i, S_{i+1}] are independent.  Inside a segment, put the
//      segment-local budget R = T - (S_i - 1) * B.  With offset p measured
//      from S_i (p = 0 is S_i itself):
//        - slow from S_i reaches every offset d <= floor(R / A);
//        - a semiexpress stop at offset p (needs p * C <= R) lets you ride
//          semi to p and then slow, reaching p .. p + floor((R - p*C)/A).
//      Note p*C is always better than p*A, so "slow first, reboard semi"
//      is never useful.  Stops of earlier segments cannot help later ones:
//      riding semi past S_{i+1} costs (S_{i+1}-S_i)*C > express cost.
//
// Greedy inside a segment
//   Reachable offsets always form a prefix [0, r].
//   r0 = min(L-1, R/A)                    (L = S_{i+1} - S_i)
//   next stop p = r+1 (the first uncovered station).  Stops placed deeper
//   cannot be better: f(p) = floor((R - p*C)/A) decreases with p and
//   p + f(p) grows by at most 1 when p grows by 1, so the frontier stop
//   covers at least as much as any stop behind or ahead of it.  A stop at
//   q > r+1 would leave the hole (r, q) uncovered and q + f(q) <= r+1+f(r+1).
//   So take p = r+1 while p*C <= R:
//       r' = min(L-1, p + (R - p*C)/A)
//       gain = r' - r
//   The gains of one segment are non-increasing (same reason as above), so
//   the K-M global best gains are obtained by a max-heap holding the next
//   gain of every segment.
//
// Complexity: O((M + K) log M) time with 64-bit integers, O(M) memory.
// All sums are at most 1e9 + 1e18 products, well inside signed long long.
//
// Subtask coverage: the single formula covers every subtask:
//   18%  N<=300, K-M=2, A<=1e6, T<=1e9  -> fine
//   30%  N<=300                          -> fine
//   100% N<=1e9, M<=K<=3000, T<=1e18     -> fine

#include <cstdio>
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ll N;
    int M, K;
    if (scanf("%lld %d %d", &N, &M, &K) != 3) return 1;
    ll A, B, C;
    if (scanf("%lld %lld %lld", &A, &B, &C) != 3) return 1;
    ll T;
    if (scanf("%lld", &T) != 1) return 1;

    vector<ll> S(M);
    for (int i = 0; i < M; ++i) scanf("%lld", &S[i]);

    ll ans = 0;

    // (1) express stops reachable in T: S_i needs (S_i - 1) * B minutes.
    for (int i = 1; i < M; ++i)
        if ((S[i] - 1) * B <= T) ++ans;

    // Per segment state kept for the heap: remaining budget R, length L,
    // current reachable prefix r.
    int seg = M - 1;
    vector<ll> R(seg, 0), L(seg, 0), r(seg, 0);

    // Heap of (gain, segment id): the next gain of each segment.
    priority_queue<pair<ll, int> > heap;

    for (int i = 0; i < seg; ++i) {
        R[i] = T - (S[i] - 1) * B;
        if (R[i] < 0) continue;              // cannot even reach S_i
        L[i] = S[i + 1] - S[i];
        if (L[i] <= 1) continue;             // no station strictly inside
        r[i] = min(L[i] - 1, R[i] / A);      // slow-only prefix length
        ans += r[i];
        if (r[i] >= L[i] - 1) continue;      // whole segment already done
        ll p = r[i] + 1;
        if (p * C > R[i]) continue;          // semi cannot reach the frontier
        ll nr = p + (R[i] - p * C) / A;
        if (nr > L[i] - 1) nr = L[i] - 1;
        heap.push(make_pair(nr - r[i], i));
    }

    // Pop the K-M best gains; after using one, offer the next gain of the
    // same segment (gains per segment are non-increasing).
    ll extra = (ll)K - M;
    while (extra > 0 && !heap.empty()) {
        pair<ll, int> top = heap.top();
        heap.pop();
        ll gain = top.first;
        int i = top.second;
        ans += gain;
        --extra;

        ll nr = r[i] + gain;                 // == new prefix length
        r[i] = nr;
        if (nr >= L[i] - 1) continue;
        ll p = nr + 1;
        if (p * C > R[i]) continue;
        ll nn = p + (R[i] - p * C) / A;
        if (nn > L[i] - 1) nn = L[i] - 1;
        if (nn > nr) heap.push(make_pair(nn - nr, i));
    }

    printf("%lld\n", ans);
    return 0;
}
