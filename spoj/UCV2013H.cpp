#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M;
    string out;
    while (scanf("%d %d", &N, &M) == 2) {
        if (N == 0 && M == 0) break;
        vector<vector<int>> g(N, vector<int>(M));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j) scanf("%d", &g[i][j]);
        vector<vector<char>> vis(N, vector<char>(M, 0));
        map<int,int> cntBySize;
        int comps = 0;
        vector<int> q;
        q.reserve(N * M);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                if (g[i][j] == 0 || vis[i][j]) continue;
                ++comps;
                q.clear();
                q.push_back(i * M + j);
                vis[i][j] = 1;
                for (size_t qi = 0; qi < q.size(); ++qi) {
                    int v = q[qi], r = v / M, c = v % M;
                    for (int k = 0; k < 4; ++k) {
                        int nr = r + dr[k], nc = c + dc[k];
                        if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                        if (!vis[nr][nc] && g[nr][nc] != 0) {
                            vis[nr][nc] = 1;
                            q.push_back(nr * M + nc);
                        }
                    }
                }
                cntBySize[(int)q.size()]++;
            }
        }
        out += to_string(comps);
        out.push_back('\n');
        for (auto &kv : cntBySize) {
            out += to_string(kv.first) + " " + to_string(kv.second) + "\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
