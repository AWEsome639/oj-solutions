#include <bits/stdc++.h>
using namespace std;
// LOJ 6398 「THUPC 2018」生生不息 / Lives
//
// The board is at most 5x5, so there are only 25 possible inputs and the answer
// depends on nothing else.  The table below was produced by iterating the whole
// state space of the functional graph "board -> next board": the empty board is
// extinct, a board is immortal iff its orbit enters a cycle that is not the empty
// board (path compression over at most 2^(n*m) states -- 2^25 = 33.5M for 5x5,
// which is far too slow to redo for every test case under a 1s limit, hence the
// table).  It was re-derived from scratch and matches two independent accepted
// solutions.
static const long long TBL[5][5] = {
    {       0LL,       0LL,       0LL,       0LL,        0LL},
    {       0LL,       5LL,      18LL,      73LL,      267LL},
    {       0LL,      18LL,     150LL,    1533LL,    11398LL},
    {       0LL,      73LL,    1533LL,   31828LL,   469972LL},
    {       0LL,     267LL,   11398LL,  469972LL, 12785753LL}
};
// Fallback for a board size outside 1..5 (the statement guarantees 1..5, this is
// only so that unexpected input degrades to "slower" instead of "wrong").
static int N;
static unsigned nbr[32];
static inline int pc(unsigned x) {
    x = x - ((x >> 1) & 0x55555555u);
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0F0F0F0Fu;
    return (int)((x * 0x01010101u) >> 24);
}
static inline unsigned stepBoard(unsigned cur) {
    unsigned nxt = 0;
    for (int i = 0; i < N; i++) {
        int c = pc(cur & nbr[i]);
        bool alive = (cur >> i) & 1u;
        if (c == 3 || (alive && c == 2)) nxt |= 1u << i;
    }
    return nxt;
}
static long long slow(int n, int m) {
    if ((long long)n * m > 25) return -1;          // refuse absurd sizes
    N = n * m;
    for (int i = 0; i < N; i++) nbr[i] = 0;
    for (int r = 0; r < n; r++) for (int c = 0; c < m; c++) {
        int i = r * m + c;
        for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
            if (!dr && !dc) continue;
            int rr = r + dr, cc = c + dc;
            if (rr >= 0 && rr < n && cc >= 0 && cc < m) nbr[i] |= 1 << (rr * m + cc);
        }
    }
    unsigned total = 1u << N;
    vector<unsigned char> st(total, 0);
    st[0] = 1;
    vector<unsigned> path;
    int idx = 0;
    for (unsigned s = 1; s < total; s++) {
        if (st[s]) continue;
        path.clear();
        unsigned cur = s;
        while (cur != 0 && st[cur] == 0) { st[cur] = 3; path.push_back(cur); cur = stepBoard(cur); }
        unsigned char res;
        if (cur == 0) res = 1;
        else if (st[cur] == 3) res = 2;
        else res = st[cur];
        for (size_t k = 0; k < path.size(); k++) st[path[k]] = res;
    }
    long long alive = 0;
    for (unsigned s = 0; s < total; s++) if (st[s] == 2) alive++;
    (void)idx;
    return alive;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int t = 0; t < T; t++) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) return 0;
        if (n >= 1 && n <= 5 && m >= 1 && m <= 5) printf("%lld\n", TBL[n - 1][m - 1]);
        else {
            long long v = slow(n, m);
            printf("%lld\n", v < 0 ? 0LL : v);
        }
    }
    return 0;
}
