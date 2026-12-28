#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int caseNo, m, n;
    while (cin >> caseNo) {
        if (caseNo == 0) break;
        cin >> m >> n;
        vector<string> g(m);
        for (int i = 0; i < m; i++) cin >> g[i];
        vector<vector<int>> rt(m, vector<int>(n,0)), lf(m, vector<int>(n,0));
        vector<vector<int>> dn(m, vector<int>(n,0)), up(m, vector<int>(n,0));
        vector<vector<int>> dr(m, vector<int>(n,0)), dl(m, vector<int>(n,0));
        vector<vector<int>> ur(m, vector<int>(n,0)), ul(m, vector<int>(n,0));
        auto one = [&](int r, int c) { return r >= 0 && r < m && c >= 0 && c < n && g[r][c] == '1'; };
        for (int r = 0; r < m; r++) {
            for (int c = n - 1; c >= 0; c--) if (one(r,c)) rt[r][c] = 1 + (c+1<n ? rt[r][c+1] : 0);
            for (int c = 0; c < n; c++) if (one(r,c)) lf[r][c] = 1 + (c-1>=0 ? lf[r][c-1] : 0);
        }
        for (int c = 0; c < n; c++) {
            for (int r = m - 1; r >= 0; r--) if (one(r,c)) dn[r][c] = 1 + (r+1<m ? dn[r+1][c] : 0);
            for (int r = 0; r < m; r++) if (one(r,c)) up[r][c] = 1 + (r-1>=0 ? up[r-1][c] : 0);
        }
        for (int r = m - 1; r >= 0; r--) for (int c = n - 1; c >= 0; c--) if (one(r,c)) dr[r][c] = 1 + (r+1<m && c+1<n ? dr[r+1][c+1] : 0);
        for (int r = m - 1; r >= 0; r--) for (int c = 0; c < n; c++) if (one(r,c)) dl[r][c] = 1 + (r+1<m && c-1>=0 ? dl[r+1][c-1] : 0);
        for (int r = 0; r < m; r++) for (int c = n - 1; c >= 0; c--) if (one(r,c)) ur[r][c] = 1 + (r-1>=0 && c+1<n ? ur[r-1][c+1] : 0);
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (one(r,c)) ul[r][c] = 1 + (r-1>=0 && c-1>=0 ? ul[r-1][c-1] : 0);
        long long best2 = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (g[r][c] != '1') continue;
                // Type 1: horizontal leg + vertical leg
                int hlen[2] = {rt[r][c]-1, lf[r][c]-1}; // right, left
                int vlen[2] = {dn[r][c]-1, up[r][c]-1}; // down, up
                for (int hi = 0; hi < 2; hi++) {
                    if (hlen[hi] <= 0) continue;
                    for (int vi = 0; vi < 2; vi++) {
                        if (vlen[vi] <= 0) continue;
                        int lim = min(hlen[hi], vlen[vi]);
                        for (int L = lim; L >= 1; L--) {
                            bool ok;
                            if (hi == 0 && vi == 0) { // right + down: A=(r,c+L), run DL from A
                                ok = dl[r][c+L] >= L+1;
                            } else if (hi == 0 && vi == 1) { // right + up: A=(r,c+L), run UL
                                ok = ul[r][c+L] >= L+1;
                            } else if (hi == 1 && vi == 0) { // left + down: A=(r,c-L), run DR
                                ok = dr[r][c-L] >= L+1;
                            } else { // left + up: A=(r,c-L), run UR
                                ok = ur[r][c-L] >= L+1;
                            }
                            if (ok) { best2 = max(best2, 1LL*L*L); break; }
                        }
                    }
                }
                // Type 2: perpendicular diagonal legs
                // 1: DR + DL -> horizontal hypotenuse at row r+a
                {
                    int lim = min(dr[r][c], dl[r][c]) - 1;
                    for (int a = lim; a >= 1; a--) {
                        if (rt[r+a][c-a] >= 2*a+1) { best2 = max(best2, 2LL*a*a); break; }
                    }
                }
                // 2: UR + UL -> horizontal hypotenuse at row r-a
                {
                    int lim = min(ur[r][c], ul[r][c]) - 1;
                    for (int a = lim; a >= 1; a--) {
                        if (rt[r-a][c-a] >= 2*a+1) { best2 = max(best2, 2LL*a*a); break; }
                    }
                }
                // 3: DR + UR -> vertical hypotenuse at col c+a
                {
                    int lim = min(dr[r][c], ur[r][c]) - 1;
                    for (int a = lim; a >= 1; a--) {
                        if (dn[r-a][c+a] >= 2*a+1) { best2 = max(best2, 2LL*a*a); break; }
                    }
                }
                // 4: DL + UL -> vertical hypotenuse at col c-a
                {
                    int lim = min(dl[r][c], ul[r][c]) - 1;
                    for (int a = lim; a >= 1; a--) {
                        if (dn[r-a][c-a] >= 2*a+1) { best2 = max(best2, 2LL*a*a); break; }
                    }
                }
            }
        }
        cout << caseNo << ' ' << fixed << setprecision(1) << (best2 / 2.0) << '\n';
    }
    return 0;
}
