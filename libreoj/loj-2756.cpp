#include <bits/stdc++.h>
using namespace std;

int M, N;
static string g[1005];
static string bd[2];
static char okAt[1005][1005];

static inline bool matchBlock(int i, int j) {
    return g[i][j] == bd[0][0] && g[i][j + 1] == bd[0][1] &&
           g[i + 1][j] == bd[1][0] && g[i + 1][j + 1] == bd[1][1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> M >> N)) return 0;
    for (int i = 0; i < M; i++) cin >> g[i];
    cin >> bd[0] >> bd[1];

    long long base = 0;
    for (int i = 0; i + 1 < M; i++)
        for (int j = 0; j + 1 < N; j++) {
            okAt[i][j] = (char)matchBlock(i, j);
            base += okAt[i][j];
        }

    int best = 0;
    const char letters[3] = {'J', 'O', 'I'};
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            char orig = g[i][j];
            for (int t = 0; t < 3; t++) {
                char c = letters[t];
                if (c == orig) continue;
                g[i][j] = c;
                int gain = 0;
                for (int di = -1; di <= 0; di++) {
                    for (int dj = -1; dj <= 0; dj++) {
                        int bi = i + di, bj = j + dj;
                        if (bi < 0 || bj < 0 || bi + 1 >= M || bj + 1 >= N) continue;
                        gain += (int)matchBlock(bi, bj) - (int)okAt[bi][bj];
                    }
                }
                g[i][j] = orig;
                if (gain > best) best = gain;
            }
        }
    }
    cout << base + best << "\n";
    return 0;
}
