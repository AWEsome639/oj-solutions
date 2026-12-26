#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    vector<int> players;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (S[i][j] == 'P') players.push_back(i * N + j);
    int s1 = players[0], s2 = players[1];
    if (s1 > s2) swap(s1, s2);
    int N2 = N * N;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    vector<array<int, 4>> nxt(N2);
    for (int p = 0; p < N2; ++p) {
        int x = p / N, y = p % N;
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || S[nx][ny] == '#')
                nxt[p][d] = p;
            else
                nxt[p][d] = nx * N + ny;
        }
    }
    vector<unsigned char> vis((size_t)N2 * N2, 0);
    vector<int> q;
    q.reserve(N2 * 8);
    int start = s1 * N2 + s2;
    vis[start] = 1;
    q.push_back(start);
    size_t head = 0;
    int steps = 0;
    while (head < q.size()) {
        size_t layerEnd = q.size();
        while (head < layerEnd) {
            int id = q[head++];
            int p1 = id / N2, p2 = id % N2;
            if (p1 == p2) {
                cout << steps << '\n';
                return 0;
            }
            for (int d = 0; d < 4; ++d) {
                int np1 = nxt[p1][d], np2 = nxt[p2][d];
                if (np1 > np2) swap(np1, np2);
                int nid = np1 * N2 + np2;
                if (!vis[nid]) {
                    vis[nid] = 1;
                    q.push_back(nid);
                }
            }
        }
        ++steps;
    }
    cout << -1 << '\n';
    return 0;
}
