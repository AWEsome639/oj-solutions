// LOJ 6354 "Shortest Path" (CodePlus 2018 April contest)
//
// Model (straight from the statement):
//   - cities 1..N;
//   - for every pair (i,j) a direct move with cost (i xor j) * C;
//   - plus M one-way shortcuts F -> T of cost V;
//   - ask the cheapest A -> B time.
//
// Reduction used here:
//   Let K be the smallest integer with 2^K > N and VN = 2^K.
//   Build the hypercube H on vertices {0,1,...,VN-1}: for every k in
//   [0,K) we join v and (v xor 2^k) with weight (2^k) * C.  Then we add
//   every shortcut of the input unchanged and run Dijkstra from A.
//
//   Claim: for any two real cities a,b  dist_H(a,b) == dist_G(a,b).
//
//   Proof.
//   (1) dist_H <= dist_G.
//       Take any edge (i,j) of G with weight (i xor j)*C.  In H, flip
//       exactly the bits where i and j differ, one at a time; the sum of
//       the weights of these flips is C * (i xor j).  So every G move is
//       available in H at the same price, and all shortcuts are present
//       in H too.  Hence H never needs more than G.
//
//   (2) dist_G <= dist_H.
//       Consider an arbitrary walk in H from a to b.  Cut it at the real
//       cities where it takes a shortcut; what remains are maximal runs of
//       bit-flip steps.  A run that leaves a real city u and reaches a real
//       city v costs C * sum(2^k over its flips) >= C * (u xor v), because
//       for every bit that differs between u and v the number of flips of
//       that bit is odd, hence at least one.  Replacing each run by the
//       direct G move u -> v (cost (u xor v)*C) never increases the price,
//       and every shortcut is kept.  So the same walk exists in G with cost
//       no larger.  Hence G never needs more than H.
//
//   Both directions give equality, so Dijkstra on H is exact.
//
//   (A walk may pass through H-vertices above N; that is harmless: such a
//   vertex only appears inside a run of flips, and (2) replaces the whole
//   run by one direct G move between its two real endpoints.  For i,j <= N
//   flipping bits keeps the value below 2^K, so VN = 2^K vertices suffice.)
//
// Complexity:
//   O((VN * K + M) log VN) time, O(VN + M) memory.
//   VN < 2N, so K <= 17 for N <= 1e5; nothing here is sized from inputs
//   that are assumed to obey the limits (all arrays are allocated exactly).

#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <utility>

using namespace std;

static const long long INF = (long long)4e18;

static char ibuf[1 << 23];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// Reads the next non-negative integer; returns 0 at end of file.
static long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    long long n = readInt();
    long long m = readInt();
    long long c = readInt();
    if (n <= 0) return 0;

    int N = (int)n;
    int M = (int)m;
    long long C = c;

    // Smallest K with 2^K > N.
    int K = 1;
    while ((1LL << K) <= (long long)N) ++K;
    int VN = (1 << K);

    vector<int> head((size_t)VN, -1);
    vector<int> eto((size_t)M), ewt((size_t)M), enxt((size_t)M);
    for (int e = 0; e < M; ++e) {
        int f = (int)readInt();
        int t = (int)readInt();
        int w = (int)readInt();
        eto[e] = t;
        ewt[e] = w;
        enxt[e] = head[f];
        head[f] = e;
    }
    int A = (int)readInt();
    int B = (int)readInt();

    if (A == B) {
        printf("0\n");
        return 0;
    }

    vector<long long> dist((size_t)VN, INF);
    dist[A] = 0;

    typedef pair<long long, int> State;
    priority_queue<State, vector<State>, greater<State> > pq;
    pq.push(State(0, A));

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();
        long long d = cur.first;
        int v = cur.second;
        if (d != dist[v]) continue;
        if (v == B) break;

        // Hypercube neighbours: flip bit k, price 2^k * C.
        for (int k = 0; k < K; ++k) {
            int u = v ^ (1 << k);
            long long nd = d + (long long)(1LL << k) * C;
            if (nd < dist[u]) {
                dist[u] = nd;
                pq.push(State(nd, u));
            }
        }
        // Input shortcuts.
        for (int e = head[v]; e != -1; e = enxt[e]) {
            int u = eto[e];
            long long nd = d + (long long)ewt[e];
            if (nd < dist[u]) {
                dist[u] = nd;
                pq.push(State(nd, u));
            }
        }
    }

    printf("%lld\n", dist[B]);
    return 0;
}
