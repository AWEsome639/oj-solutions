#include <bits/stdc++.h>
using namespace std;

struct Poly {
    int s = 0;
    vector<char> cell;
    bool ok = true;
};

static Poly compress(const vector<pair<int,int> >& p) {
    Poly R;
    int n = (int)p.size();
    vector<int> vX, vY;   /* vertical edges: x, ylo, yhi (vY holds pairs) */
    vector<int> hY;
    for (int i = 0; i < n; i++) {
        int a = i, b = (i + 1) % n;
        int x1 = p[a].first, y1 = p[a].second;
        int x2 = p[b].first, y2 = p[b].second;
        if (x1 == x2) { vX.push_back(x1); vY.push_back(min(y1, y2)); vY.push_back(max(y1, y2)); }
        else { hY.push_back(y1); }
    }
    vector<int> xs(vX); sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
    vector<int> ys(hY); sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
    if (xs.size() != ys.size() || xs.size() < 2) { R.ok = false; return R; }
    int s = (int)xs.size() - 1;
    R.s = s;
    R.cell.assign((size_t)s * (size_t)s, 0);
    int ev = (int)vX.size();
    for (int r = 0; r < s; r++) {
        long long cy2 = (long long)ys[r] + ys[r + 1];   /* twice the row centre */
        vector<int> cross;
        for (int e = 0; e < ev; e++) {
            long long lo = 2LL * vY[2 * e], hi = 2LL * vY[2 * e + 1];
            if (lo < cy2 && cy2 < hi) {
                int xr = (int)(lower_bound(xs.begin(), xs.end(), vX[e]) - xs.begin());
                cross.push_back(xr);
            }
        }
        sort(cross.begin(), cross.end());
        if ((int)cross.size() % 2 != 0) { R.ok = false; return R; }
        for (size_t k = 0; k + 1 < cross.size(); k += 2)
            for (int x = cross[k]; x < cross[k + 1]; x++)
                R.cell[(size_t)r * (size_t)s + x] = 1;
    }
    return R;
}

/* 90 degrees clockwise inside an s x s square: (x,y) -> (s-1-y, x) */
static vector<char> rot90(const vector<char>& c, int s) {
    vector<char> d((size_t)s * (size_t)s, 0);
    for (int y = 0; y < s; y++)
        for (int x = 0; x < s; x++)
            if (c[(size_t)y * s + x]) d[(size_t)x * s + (s - 1 - y)] = 1;
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n1;
    if (!(cin >> n1)) return 0;
    vector<pair<int,int> > p1(n1);
    for (int i = 0; i < n1; i++) cin >> p1[i].first >> p1[i].second;
    int n2;
    if (!(cin >> n2)) return 0;
    vector<pair<int,int> > p2(n2);
    for (int i = 0; i < n2; i++) cin >> p2[i].first >> p2[i].second;
    Poly A = compress(p1), B = compress(p2);
    if (!A.ok || !B.ok || A.s != B.s) { cout << "no\n"; return 0; }
    vector<char> cur = B.cell;
    for (int k = 0; k < 4; k++) {
        if (cur == A.cell) { cout << "yes\n"; return 0; }
        cur = rot90(cur, B.s);
    }
    cout << "no\n";
    return 0;
}
