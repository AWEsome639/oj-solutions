#include <bits/stdc++.h>
using namespace std;

/*
  Planar min s-t cut on a grid graph  ->  shortest path in the dual graph.

  Each cell (i,j), 1<=i<=N-1, 1<=j<=M-1, is split by its diagonal
  (i,j)-(i+1,j+1) into two triangles:
     U(i,j) : upper-right triangle, node id 2*idx
     L(i,j) : lower-left  triangle, node id 2*idx+1
  with idx = (i-1)*(M-1) + (j-1).

  The outer face is split into two parts:
     source S = outside region touching the bottom and the left border
     sink   T = outside region touching the top and the right border

  Every primal edge becomes a dual edge crossing it:
     horizontal h[i][j] : L(i-1,j) -- U(i,j)   (T -- U(1,j) on the top border,
                                                L(N-1,j) -- S on the bottom border)
     vertical   v[i][j] : U(i,j-1) -- L(i,j)   (S -- L(i,1) on the left border,
                                                U(i,M-1) -- T on the right border)
     diagonal   d[i][j] : U(i,j)   -- L(i,j)
  Answer = Dijkstra distance from S to T.
*/

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc_() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc_();
    while (c != -1 && c <= 32) c = gc_();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc_(); }
    return x;
}

int main() {
    int N = readInt();
    int M = readInt();
    if (N < 2 || M < 2) { printf("0\n"); return 0; }

    const int C = M - 1;                 // cells per row
    const int HR = M - 1;                // horizontal edges per row

    vector<int> h((size_t)N * HR);            // h[i][j], i=1..N,   j=1..M-1
    for (size_t k = 0; k < h.size(); k++) h[k] = readInt();
    vector<int> vg((size_t)(N - 1) * M);      // v[i][j], i=1..N-1, j=1..M
    for (size_t k = 0; k < vg.size(); k++) vg[k] = readInt();
    vector<int> dg((size_t)(N - 1) * C);      // d[i][j], i=1..N-1, j=1..M-1
    for (size_t k = 0; k < dg.size(); k++) dg[k] = readInt();

    const int cells = C * (N - 1);
    const int V = 2 * cells;             // node count of the dual graph
    const int T = V;                     // sink id (source is only used for init)

    const long long INF = (long long)4e18;
    vector<long long> dist((size_t)V + 1, INF);

    const int SH = 22;                   // pack (distance, node) into one key
    const long long MASK = (1LL << SH) - 1;
    priority_queue<long long, vector<long long>, greater<long long> > pq;

    // ---- initialize from the source side S ----
    // left border: S -- L(i,1) with cost v[i][1]
    for (int i = 1; i <= N - 1; i++) {
        long long w = vg[(size_t)(i - 1) * M];
        int node = 2 * ((i - 1) * C) + 1;
        if (w < dist[node]) { dist[node] = w; pq.push((w << SH) | (long long)node); }
    }
    // bottom border: S -- L(N-1,j) with cost h[N][j]
    for (int j = 1; j <= M - 1; j++) {
        long long w = h[(size_t)(N - 1) * HR + (j - 1)];
        int node = 2 * ((N - 2) * C + (j - 1)) + 1;
        if (w < dist[node]) { dist[node] = w; pq.push((w << SH) | (long long)node); }
    }

    while (!pq.empty()) {
        long long key = pq.top(); pq.pop();
        long long d = key >> SH;
        int u = (int)(key & MASK);
        if (u == T) { printf("%lld\n", d); return 0; }
        if (d > dist[u]) continue;

        int idx = u >> 1;
        int i = idx / C + 1;
        int j = idx % C + 1;

        if (u & 1) {
            // ---- L(i,j) ----
            if (i < N - 1) {                 // bottom edge h[i+1][j] -> U(i+1,j)
                long long w = h[(size_t)i * HR + (j - 1)];
                int nx = 2 * (i * C + (j - 1));
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            }
            if (j >= 2) {                    // left edge v[i][j] -> U(i,j-1)
                long long w = vg[(size_t)(i - 1) * M + (j - 1)];
                int nx = 2 * (idx - 1);
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            }
            {                                // diagonal -> U(i,j)
                long long w = dg[idx];
                int nx = 2 * idx;
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            }
        } else {
            // ---- U(i,j) ----
            if (i >= 2) {                    // top edge h[i][j] -> L(i-1,j)
                long long w = h[(size_t)(i - 1) * HR + (j - 1)];
                int nx = 2 * (idx - C) + 1;
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            } else {                         // top border -> T
                long long nd = d + (long long)h[j - 1];
                if (nd < dist[T]) { dist[T] = nd; pq.push((nd << SH) | (long long)T); }
            }
            if (j <= C - 1) {                // right edge v[i][j+1] -> L(i,j+1)
                long long w = vg[(size_t)(i - 1) * M + j];
                int nx = 2 * (idx + 1) + 1;
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            } else {                         // right border -> T
                long long nd = d + (long long)vg[(size_t)(i - 1) * M + (M - 1)];
                if (nd < dist[T]) { dist[T] = nd; pq.push((nd << SH) | (long long)T); }
            }
            {                                // diagonal -> L(i,j)
                long long w = dg[idx];
                int nx = 2 * idx + 1;
                long long nd = d + w;
                if (nd < dist[nx]) { dist[nx] = nd; pq.push((nd << SH) | (long long)nx); }
            }
        }
    }
    printf("%lld\n", dist[T]);
    return 0;
}
