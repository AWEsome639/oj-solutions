#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20005;

vector<int> g[MAXN];
int matchR[MAXN];
int seen[MAXN];
int timerTag = 0;

bool augment(int u) {
    for (int v : g[u]) {
        if (seen[v] == timerTag) continue;
        seen[v] = timerTag;

        if (matchR[v] == 0 || augment(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int answer = 0;
    int columns = 0;

    for (int i = 1; i < MAXN; ++i) {
        // Edge i -> j (i > j) if i + j is a perfect square.
        for (int s = 2; s * s < 2 * i; ++s) {
            int j = s * s - i;
            if (j >= 1) {
                g[i].push_back(j);
            }
        }

        ++timerTag;

        if (!augment(i)) {
            ++columns;
            if (columns > n) {
                answer = i - 1;
                break;
            }
            // The matching is still maximum, but swap the oldest ball on a
            // reachable right vertex for the new ball i.  This keeps the path
            // count unchanged and yields the canonical (newest-on-top) cover,
            // e.g. [1,8],[2,7,9],[3,6,10],[4,5,11] for n = 4.
            if (!g[i].empty()) {
                int v = g[i][0];
                matchR[v] = i;
            }
        }
    }

    cout << answer << '\n';

    vector<int> succ(answer + 1, 0);
    vector<int> pred(answer + 1, 0);

    for (int v = 1; v <= answer; ++v) {
        if (matchR[v] != 0) {
            int u = matchR[v];
            succ[u] = v;
            pred[v] = u;
        }
    }

    vector<vector<int>> paths;

    for (int i = 1; i <= answer; ++i) {
        if (pred[i] == 0) {
            vector<int> path;

            for (int u = i; u != 0; u = succ[u]) {
                path.push_back(u);
            }

            reverse(path.begin(), path.end());
            paths.push_back(path);
        }
    }

    for (int i = 0; i < (int)paths.size(); ++i) {
        for (int j = 0; j < (int)paths[i].size(); ++j) {
            if (j) cout << ' ';
            cout << paths[i][j];
        }
        cout << '\n';
    }

    for (int i = (int)paths.size(); i < n; ++i) {
        cout << '\n';
    }

    return 0;
}
