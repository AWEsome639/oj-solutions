#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x, y, z, A, B;
    scanf("%d %d %d %d %d %d", &n, &x, &y, &z, &A, &B);
    // state: money, rep, employees, ad timer (0 = idle)
    int maxE = 60;
    vector<vector<vector<vector<char>>>> vis(
        A + 1, vector<vector<vector<char>>>(
                   B + 1, vector<vector<char>>(maxE + 1, vector<char>(4, 0))));
    struct St { int m, r, e, t; };
    queue<St> q;
    q.push({0, 0, n, 0});
    vis[0][0][n][0] = 1;
    int day = 0;
    while (!q.empty()) {
        int sz = q.size();
        while (sz--) {
            St s = q.front(); q.pop();
            if (s.m >= A && s.r >= B) { printf("%d\n", day); return 0; }
            for (int mw = 0; mw <= s.e; mw++) {
                int nm = min(A, s.m + mw * x);
                int nr = min(B, s.r + (s.e - mw) * y);
                int ne = s.e;
                int nt = s.t;
                if (nt > 0) {
                    nt--;
                    if (nt == 0) ne++;
                }
                // option: no ad
                if (!vis[nm][nr][ne][nt]) {
                    vis[nm][nr][ne][nt] = 1;
                    q.push({nm, nr, ne, nt});
                }
                // option: place ad if idle and affordable
                if (s.t == 0 && nm >= z) {
                    int nm2 = nm - z;
                    int nt2 = 3;
                    if (!vis[nm2][nr][ne][nt2]) {
                        vis[nm2][nr][ne][nt2] = 1;
                        q.push({nm2, nr, ne, nt2});
                    }
                }
            }
        }
        day++;
    }
    return 0;
}
// Time: O(A*B*E*4), Memory: O(A*B*E*4)
