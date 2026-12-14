#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int n, m, a, b;
        scanf("%d %d %d %d", &n, &m, &a, &b);
        vector<string> paper(n);
        for (int i = 0; i < n; i++) {
            char buf[1005];
            scanf("%s", buf);
            paper[i] = buf;
        }
        vector<pair<int,int>> off;
        int minDx = a;
        for (int i = 0; i < a; i++) {
            char buf[1005];
            scanf("%s", buf);
            for (int j = 0; j < b; j++) {
                if (buf[j] == 'x') {
                    off.push_back({i, j});
                    minDx = min(minDx, i);
                }
            }
        }
        vector<vector<char>> cov(n, vector<char>(m, 0));
        bool ok = true;
        while (true) {
            int tr = -1, tc = -1;
            for (int i = 0; i < n && tr < 0; i++)
                for (int j = 0; j < m; j++)
                    if (paper[i][j] == 'x' && !cov[i][j]) { tr = i; tc = j; break; }
            if (tr < 0) break;
            bool placed = false;
            for (auto &s : off) {
                if (s.first != minDx) continue;
                int ar = tr - s.first;
                int ac = tc - s.second;
                if (ar < 0 || ac < 0) continue;
                bool good = true;
                for (auto &t : off) {
                    int rr = ar + t.first, cc = ac + t.second;
                    if (rr >= n || cc >= m || paper[rr][cc] != 'x' || cov[rr][cc]) { good = false; break; }
                }
                if (good) {
                    for (auto &t : off) cov[ar + t.first][ac + t.second] = 1;
                    placed = true;
                    break;
                }
            }
            if (!placed) { ok = false; break; }
        }
        printf("%s\n", ok ? "TAK" : "NIE");
    }
    return 0;
}
// Time: O(n m + placements * |stamp|), Memory: O(n m)
