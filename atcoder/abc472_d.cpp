#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    long long K;
    cin >> H >> W >> K;
    vector<string> S(H);
    for (int i = 0; i < H; i++) cin >> S[i];

    int N = H * W;
    vector<int> dist(N, -1);
    queue<int> q;

    // Find safe empty cells: no bomb in row and no bomb in column
    vector<bool> rowHasBomb(H, false), colHasBomb(W, false);
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (S[i][j] == '#') {
                rowHasBomb[i] = true;
                colHasBomb[j] = true;
            }
        }
    }

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (S[i][j] == '.' && !rowHasBomb[i] && !colHasBomb[j]) {
                int idx = i * W + j;
                dist[idx] = 0;
                q.push(idx);
            }
        }
    }

    // BFS from all safe empty cells simultaneously
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        int r = u / W, c = u % W;
        int d = dist[u];
        if (d >= K) continue;
        // up
        if (r > 0 && S[r-1][c] == '.') {
            int v = (r-1) * W + c;
            if (dist[v] == -1) {
                dist[v] = d + 1;
                q.push(v);
            }
        }
        // down
        if (r + 1 < H && S[r+1][c] == '.') {
            int v = (r+1) * W + c;
            if (dist[v] == -1) {
                dist[v] = d + 1;
                q.push(v);
            }
        }
        // left
        if (c > 0 && S[r][c-1] == '.') {
            int v = r * W + (c-1);
            if (dist[v] == -1) {
                dist[v] = d + 1;
                q.push(v);
            }
        }
        // right
        if (c + 1 < W && S[r][c+1] == '.') {
            int v = r * W + (c+1);
            if (dist[v] == -1) {
                dist[v] = d + 1;
                q.push(v);
            }
        }
    }

    long long ans = 0;
    for (int i = 0; i < N; i++) {
        if (dist[i] != -1 && dist[i] <= K) ans++;
    }
    cout << ans << "\n";

    return 0;
}
