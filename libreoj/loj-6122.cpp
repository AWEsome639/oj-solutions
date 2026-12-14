#include <bits/stdc++.h>
// 6122: round trip between westernmost and easternmost city.
// Equivalent to two internally vertex-disjoint eastward paths from 1 to N.
// State dp[i][j] (i<j): best distinct cities on two paths from 1 ending at i,j.
// Only the larger endpoint is extended, which keeps the paths disjoint.
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, V;
    if (!(cin >> N >> V)) return 0;

    vector<string> name(N + 1);
    map<string, int> id;
    for (int i = 1; i <= N; i++) {
        cin >> name[i];
        id[name[i]] = i;
    }

    vector<vector<char>> edge(N + 1, vector<char>(N + 1, 0));
    for (int e = 0; e < V; e++) {
        string a, b;
        cin >> a >> b;
        int x = id[a], y = id[b];
        if (x > y) swap(x, y);
        edge[x][y] = 1;
    }

    const int NEG = -1;
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, NEG));
    vector<vector<int>> parI(N + 1, vector<int>(N + 1, -1));
    vector<vector<int>> parJ(N + 1, vector<int>(N + 1, -1));
    vector<vector<int>> parK(N + 1, vector<int>(N + 1, -1));

    for (int j = 2; j <= N; j++) {
        if (edge[1][j]) dp[1][j] = 2;
    }

    for (int j = 2; j <= N; j++) {
        for (int i = 1; i < j; i++) {
            for (int k = 1; k < j; k++) {
                if (!edge[min(k, j)][max(k, j)]) continue;
                int pi = min(i, k), pj = max(i, k);
                if (pi == pj) continue;
                if (dp[pi][pj] == NEG) continue;
                if (dp[pi][pj] + 1 > dp[i][j]) {
                    dp[i][j] = dp[pi][pj] + 1;
                    parI[i][j] = pi;
                    parJ[i][j] = pj;
                    parK[i][j] = k;
                }
            }
        }
    }

    int best = NEG, bi = -1, bj = -1;
    for (int i = 1; i < N; i++) {
        if (dp[i][N] != NEG && edge[i][N] && dp[i][N] > best) {
            best = dp[i][N];
            bi = i;
            bj = N;
        }
    }
    if (best == NEG) {
        cout << "No Solution!\n";
        return 0;
    }

    // Reconstruct chosen edges: each step records edge k -> j.
    vector<vector<int>> nxt(N + 1), prv(N + 1);
    int ci = bi, cj = bj;
    while (parK[ci][cj] != -1) {
        int k = parK[ci][cj], j = cj;
        nxt[k].push_back(j);
        prv[j].push_back(k);
        int ni = parI[ci][cj], nj = parJ[ci][cj];
        ci = ni; cj = nj;
    }
    // base state (1, cj): edge 1 -> cj
    if (cj != 1) {
        nxt[1].push_back(cj);
        prv[cj].push_back(1);
    }
    // closing edge: the other path reaches N from bi
    if (bi != 1 && bi != N) {
        nxt[bi].push_back(N);
        prv[N].push_back(bi);
    }

    // Walk the two chains starting from city 1.
    vector<vector<int>> paths;
    vector<int> startNeighbors = nxt[1];
    for (int s : startNeighbors) {
        vector<int> path;
        path.push_back(1);
        int cur = s, prev = 1;
        while (true) {
            path.push_back(cur);
            int nn = -1;
            for (int x : nxt[cur]) if (x != prev) { nn = x; break; }
            if (nn == -1) break;
            prev = cur; cur = nn;
        }
        paths.push_back(path);
    }

    // Both chains end at N. Print the first forward, the second backward to 1.
    vector<int> forward = paths[0];
    vector<int> backward = paths.size() > 1 ? paths[1] : vector<int>();

    cout << best << "\n";
    for (int x : forward) cout << name[x] << "\n";
    for (int i = (int)backward.size() - 2; i >= 0; i--) cout << name[backward[i]] << "\n";
    if (backward.empty()) cout << name[1] << "\n";
    return 0;
}
