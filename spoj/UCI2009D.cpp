#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> adj[64];
bool isEmerald[64];
unordered_set<unsigned long long> octaves;

void dfs(int v, int depth, unsigned long long mask) {
    if (depth == 8) {
        octaves.insert(mask);
        return;
    }

    for (int to : adj[v]) {
        unsigned long long bit = 1ULL << to;
        if ((mask & bit) == 0) {
            dfs(to, depth + 1, mask | bit);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (T--) {
        cin >> n;

        vector<string> grid(n);
        for (int i = 0; i < n; ++i) {
            cin >> grid[i];
        }

        for (int i = 0; i < n * n; ++i) {
            adj[i].clear();
            isEmerald[i] = false;
        }

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 'X') {
                    isEmerald[r * n + c] = true;
                }
            }
        }

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (!isEmerald[r * n + c]) continue;

                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                    if (isEmerald[nr * n + nc]) {
                        adj[r * n + c].push_back(nr * n + nc);
                    }
                }
            }
        }

        octaves.clear();

        for (int i = 0; i < n * n; ++i) {
            if (isEmerald[i]) {
                dfs(i, 1, 1ULL << i);
            }
        }

        cout << octaves.size() << '\n';
    }

    return 0;
}
