#include <bits/stdc++.h>
using namespace std;

struct Seg {
    int idx, lo, hi, len;
};

int n, m;
vector<Seg> H, V;
vector<string> g;

// Can we place m disjoint runways of length L?
// m<=2.  Two segments of the same orientation never share a cell (distinct
// maximal runs live in distinct rows/columns), and a single maximal run of
// length >= 2L can host two of them.  The only delicate case is one horizontal
// and one vertical run: they may cross, but each segment may be shifted inside
// its run, so the crossing cell can be dodged when the run reaches L cells on
// one side of it.
bool check(int L) {
    int cntH = 0, cntV = 0;
    const Seg *ph = 0, *pv = 0;
    for (size_t i = 0; i < H.size(); i++) {
        if (H[i].len < L) continue;
        if (m == 2 && H[i].len >= 2 * L) return true;
        cntH++; ph = &H[i];
    }
    for (size_t i = 0; i < V.size(); i++) {
        if (V[i].len < L) continue;
        if (m == 2 && V[i].len >= 2 * L) return true;
        cntV++; pv = &V[i];
    }
    if (m == 1) return cntH + cntV > 0;
    if (cntH >= 2 || cntV >= 2) return true;
    if (cntH == 1 && cntV == 1) {
        const Seg &hh = *ph;   // row = hh.idx, columns [hh.lo, hh.hi]
        const Seg &vv = *pv;   // col = vv.idx, rows    [vv.lo, vv.hi]
        int x = vv.idx, y = hh.idx;
        bool crosses = (hh.lo <= x && x <= hh.hi && vv.lo <= y && y <= vv.hi);
        if (!crosses) return true;
        // the two segments only share a cell if h's row lies inside v's segment
        // AND v's column lies inside h's segment; it is enough that ONE of the
        // two segments can be shifted away from the crossing line.
        bool hok = (x - hh.lo >= L) || (hh.hi - x >= L);   // h avoids column x
        bool vok = (y - vv.lo >= L) || (vv.hi - y >= L);   // v avoids row y
        return hok || vok;
    }
    return false;
}

int main() {
    scanf("%d %d", &n, &m);
    g.resize(n);
    for (int i = 0; i < n; i++) {
        char buf[1505];
        scanf("%s", buf);
        g[i] = buf;
    }
    for (int r = 0; r < n; r++) {
        int c = 0;
        while (c < n) {
            if (g[r][c] == '.') {
                int s = c;
                while (c < n && g[r][c] == '.') c++;
                H.push_back(Seg{r, s, c - 1, c - s});
            } else c++;
        }
    }
    for (int c = 0; c < n; c++) {
        int r = 0;
        while (r < n) {
            if (g[r][c] == '.') {
                int s = r;
                while (r < n && g[r][c] == '.') r++;
                V.push_back(Seg{c, s, r - 1, r - s});
            } else r++;
        }
    }
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (check(mid)) lo = mid; else hi = mid - 1;
    }
    printf("%d\n", lo);
    return 0;
}
// Time: O(n^2 log n), Memory: O(n^2)
