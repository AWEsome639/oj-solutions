#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) {
        char buf[300];
        scanf("%s", buf);
        g[i] = string(buf);
        while ((int)g[i].size() < M) g[i].push_back('.');
    }
    vector<vector<char> > vis(N, vector<char>(M, 0));
    vector<int> qr, qc;
    // BFS from boundary to mark outside-reachable cells
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if ((i == 0 || i == N - 1 || j == 0 || j == M - 1) && g[i][j] != '#' && !vis[i][j]) {
                vis[i][j] = 1;
                qr.push_back(i); qc.push_back(j);
            }
        }
    }
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    size_t head = 0;
    while (head < qr.size()) {
        int r = qr[head], c = qc[head];
        head++;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
            if (vis[nr][nc] || g[nr][nc] == '#') continue;
            vis[nr][nc] = 1;
            qr.push_back(nr); qc.push_back(nc);
        }
    }
    long long surviveSheep = 0, surviveWolf = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (g[i][j] == '#' || vis[i][j]) continue;
            // BFS sector
            qr.clear(); qc.clear();
            vis[i][j] = 1;
            qr.push_back(i); qc.push_back(j);
            size_t h = 0;
            int sheep = 0, wolf = 0;
            while (h < qr.size()) {
                int r = qr[h], c = qc[h];
                h++;
                if (g[r][c] == 'k') sheep++;
                else if (g[r][c] == 'v') wolf++;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                    if (vis[nr][nc] || g[nr][nc] == '#') continue;
                    vis[nr][nc] = 1;
                    qr.push_back(nr); qc.push_back(nc);
                }
            }
            if (sheep > wolf) surviveSheep += sheep;
            else surviveWolf += wolf;
        }
    }
    printf("%lld %lld\n", surviveSheep, surviveWolf);
    return 0;
}
