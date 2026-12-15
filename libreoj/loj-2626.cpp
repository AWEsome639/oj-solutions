#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x, y, z, A, B;
    if (scanf("%d %d %d %d %d %d", &n, &x, &y, &z, &A, &B) != 6) return 0;
    int capM = max(A, z);
    const int maxE = 45;
    vector<vector<vector<array<char,4>>>> vis(
        capM + 1, vector<vector<array<char,4>>>(
            B + 1, vector<array<char,4>>(maxE + 1)));
    for (int m = 0; m <= capM; m++)
        for (int r = 0; r <= B; r++)
            for (int e = 0; e <= maxE; e++)
                for (int t = 0; t < 4; t++) vis[m][r][e][t] = 0;
    struct St { int m, r, e, t; };
    vector<St> q;
    q.reserve((capM + 1) * (B + 1) * (maxE + 1) * 4);
    q.push_back({0, 0, n, 0});
    vis[0][0][n][0] = 1;
    int head = 0;
    int day = 0;
    while (head < (int)q.size()) {
        int end = (int)q.size();
        while (head < end) {
            St s = q[head++];
            if (s.m >= A && s.r >= B) { printf("%d\n", day); return 0; }
            int ne = s.e, nt = s.t;
            if (nt > 0) {
                nt--;
                if (nt == 0) ne++;
            }
            for (int mw = 0; mw <= s.e; mw++) {
                int rawM = s.m + mw * x;
                int nm = rawM > capM ? capM : rawM;
                int nr = s.r + (s.e - mw) * y;
                if (nr > B) nr = B;
                if (!vis[nm][nr][ne][nt]) {
                    vis[nm][nr][ne][nt] = 1;
                    q.push_back({nm, nr, ne, nt});
                }
                // can post next ad on an idle day or on the arrival day;
                // today's income is accounted before paying z (surplus above cap can still pay z)
                if (nt == 0 && rawM >= z && ne < maxE) {
                    int nm2 = rawM - z;
                    if (nm2 > capM) nm2 = capM;
                    if (!vis[nm2][nr][ne][3]) {
                        vis[nm2][nr][ne][3] = 1;
                        q.push_back({nm2, nr, ne, 3});
                    }
                }
            }
        }
        day++;
    }
    return 0;
}
