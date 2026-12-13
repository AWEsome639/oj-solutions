#include <bits/stdc++.h>
using namespace std;

/* bzoj-P4823 [Cqoi2017] Lao C's Blocks
 *
 * Colour class of cell (x = column, y = row) is fixed by (x mod 4, y mod 2):
 *   x%4==1: y odd -> BLACK , y even -> WHITE
 *   x%4==2: y odd -> BLUE  , y even -> RED
 *   x%4==3: y odd -> RED   , y even -> BLUE
 *   x%4==0: y odd -> WHITE , y even -> BLACK
 *
 * The hated shape is exactly a 4-cell chain  RED -(adj)- BLUE -(adj)- BLACK -(adj)- WHITE,
 * so the answer is the minimum weighted vertex cut of that layered graph:
 *   S -> red   capacity w(red)
 *   red -> blue (adjacent)  capacity INF
 *   blue -> black (adjacent) capacity min(w(blue), w(black))   [each blue has exactly
 *                                 one black neighbour and vice versa, so this pair edge
 *                                 is exactly "delete the cheaper of the two"]
 *   black -> white (adjacent) capacity INF
 *   white -> T capacity w(white)
 * Max flow (Dinic) = min cut = answer.
 */

static const int INF = 1000000007;

static int nNode, SRC, SNK;
static vector<int> head_, nxt_, to_, cap_;
static vector<int> lev_, cur_, que_;

static void addEdge(int u, int v, int c) {
    to_.push_back(v); cap_.push_back(c); nxt_.push_back(head_[u]); head_[u] = (int)to_.size() - 1;
    to_.push_back(u); cap_.push_back(0); nxt_.push_back(head_[v]); head_[v] = (int)to_.size() - 1;
}

/* levels = distance to the sink measured on reverse residual edges.
 * (Measuring distance from the source gives far more phases on this layered graph.) */
static bool bfs() {
    for (int i = 0; i < nNode; i++) lev_[i] = -1;
    int qh = 0, qt = 0;
    que_[qt++] = SNK; lev_[SNK] = 0;
    while (qh < qt) {
        int u = que_[qh++];
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (lev_[v] == -1 && cap_[e ^ 1] > 0) {
                lev_[v] = lev_[u] + 1;
                que_[qt++] = v;
            }
        }
    }
    return lev_[SRC] != -1;
}

static int dfs(int u, int f) {
    if (u == SNK) return f;
    int got = 0;
    for (int &e = cur_[u]; e != -1; e = nxt_[e]) {
        int v = to_[e];
        if (cap_[e] <= 0 || lev_[v] != lev_[u] - 1) continue;
        int d = dfs(v, min(f - got, cap_[e]));
        if (d > 0) {
            cap_[e] -= d;
            cap_[e ^ 1] += d;
            got += d;
            if (got == f) return got;
        }
    }
    if (got == 0) lev_[u] = -2;   /* dead end for this phase */
    return got;
}

int main() {
    int C, R, K;
    if (scanf("%d %d %d", &C, &R, &K) != 3) return 0;
    if (K <= 0) { printf("0\n"); return 0; }

    vector<int> xs(K), ys(K), ws(K);
    for (int i = 0; i < K; i++) {
        int x, y, w;
        if (scanf("%d %d %d", &x, &y, &w) != 3) return 0;
        xs[i] = x; ys[i] = y; ws[i] = w;
    }

    vector<int> col(K);
    for (int i = 0; i < K; i++) {
        int xm = xs[i] & 3, ye = ys[i] & 1;
        if (xm == 1)      col[i] = ye ? 2 : 4;
        else if (xm == 2) col[i] = ye ? 3 : 1;
        else if (xm == 3) col[i] = ye ? 1 : 3;
        else              col[i] = ye ? 4 : 2;
    }

    /* the grid can be 1e5 x 1e5 but only K <= 1e5 cells carry a block:
     * sort by key and binary search for the four neighbours */
    const long long MUL = 200005LL;
    vector<int> ord(K);
    for (int i = 0; i < K; i++) ord[i] = i;
    vector<long long> key(K);
    for (int i = 0; i < K; i++) key[i] = (long long)xs[i] * MUL + ys[i];
    sort(ord.begin(), ord.end(), [&](int a, int b) { return key[a] < key[b]; });

    vector<int> sx(K), sy(K), sc(K), sw(K);
    vector<long long> skey(K);
    for (int i = 0; i < K; i++) {
        int id = ord[i];
        sx[i] = xs[id]; sy[i] = ys[id]; sc[i] = col[id]; skey[i] = key[id]; sw[i] = ws[id];
    }

    SRC = K; SNK = K + 1; nNode = K + 2;
    head_.assign(nNode, -1);
    to_.reserve(16 * K + 8); cap_.reserve(16 * K + 8); nxt_.reserve(16 * K + 8);

    for (int i = 0; i < K; i++) {
        if (sc[i] == 1) addEdge(SRC, i, sw[i]);
        else if (sc[i] == 4) addEdge(i, SNK, sw[i]);
    }

    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (int i = 0; i < K; i++) {
        for (int dd = 0; dd < 4; dd++) {
            int nx = sx[i] + dx[dd], ny = sy[i] + dy[dd];
            if (nx < 1 || nx > C || ny < 1 || ny > R) continue;
            long long nk = (long long)nx * MUL + ny;
            int lo = 0, hi = K - 1, pos = -1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if (skey[mid] == nk) { pos = mid; break; }
                if (skey[mid] < nk) lo = mid + 1; else hi = mid - 1;
            }
            if (pos < 0) continue;
            int a = sc[i], b = sc[pos];
            if (a == 1 && b == 3) addEdge(i, pos, INF);
            else if (a == 3 && b == 2) addEdge(i, pos, sw[i] < sw[pos] ? sw[i] : sw[pos]);
            else if (a == 2 && b == 4) addEdge(i, pos, INF);
        }
    }

    lev_.assign(nNode, 0); cur_.assign(nNode, 0); que_.assign(nNode + 2, 0);
    long long flow = 0;
    while (bfs()) {
        for (int i = 0; i < nNode; i++) cur_[i] = head_[i];
        int f;
        while ((f = dfs(SRC, INF)) > 0) flow += f;
    }

    printf("%lld\n", flow);
    return 0;
}
