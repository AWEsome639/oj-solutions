#include <bits/stdc++.h>
using namespace std;

int N, T, M;
bool badPair[10][10];
int teamOf[10];
int answer = 0;

// Teams are created in order of first appearance, so each set partition into
// unlabeled teams is visited exactly once (restricted growth strings).
void dfs(int idx, int used) {
    if (used + (N - idx) < T) return;
    if (idx == N) {
        if (used == T) ++answer;
        return;
    }
    for (int t = 0; t < used; ++t) {
        bool ok = true;
        for (int j = 0; j < idx; ++j) {
            if (teamOf[j] == t && badPair[j][idx]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            teamOf[idx] = t;
            dfs(idx + 1, used);
        }
    }
    if (used < T) {
        teamOf[idx] = used;
        dfs(idx + 1, used + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> T >> M)) return 0;
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        badPair[a][b] = badPair[b][a] = true;
    }
    dfs(0, 0);
    cout << answer << '\n';
    return 0;
}
