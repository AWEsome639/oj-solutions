#include <bits/stdc++.h>
using namespace std;

struct Seg {
    int idx, lo, hi, len;
};

int n, m;
vector<Seg> H, V;
vector<string> g;

bool check(int L) {
    vector<Seg> h, v;
    for (size_t i = 0; i < H.size(); i++) if (H[i].len >= L) h.push_back(H[i]);
    for (size_t i = 0; i < V.size(); i++) if (V[i].len >= L) v.push_back(V[i]);
    if (m == 1) return !h.empty() || !v.empty();
    if (h.size() >= 2 || v.size() >= 2) return true;
    if (h.size() == 1 && v.size() == 1) {
        const Seg &hh = h[0];
        const Seg &vv = v[0];
        bool cross = (vv.lo <= hh.idx && hh.idx <= vv.hi) &&
                     (hh.lo <= vv.idx && vv.idx <= hh.hi);
        return !cross;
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
                H.push_back((Seg){r, s, c - 1, c - s});
            } else c++;
        }
    }
    for (int c = 0; c < n; c++) {
        int r = 0;
        while (r < n) {
            if (g[r][c] == '.') {
                int s = r;
                while (r < n && g[r][c] == '.') r++;
                V.push_back((Seg){c, s, r - 1, r - s});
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
