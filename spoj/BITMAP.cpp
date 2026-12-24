#include <bits/stdc++.h>
using namespace std;
static char grid[200][200];
static int dista[200][200];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char line[256];
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> q;
        q.reserve(n * m);
        for (int i = 0; i < n; ++i) {
            scanf("%s", line);
            for (int j = 0; j < m; ++j) {
                grid[i][j] = line[j];
                if (line[j] == '1') { dista[i][j] = 0; q.push_back(i * m + j); }
                else dista[i][j] = -1;
            }
        }
        for (size_t qi = 0; qi < q.size(); ++qi) {
            int v = q[qi], r = v / m, c = v % m;
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                if (dista[nr][nc] == -1) {
                    dista[nr][nc] = dista[r][c] + 1;
                    q.push_back(nr * m + nc);
                }
            }
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (j) out.push_back(' ');
                out += to_string(dista[i][j]);
            }
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
