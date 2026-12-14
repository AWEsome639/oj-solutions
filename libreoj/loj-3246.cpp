#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;

int N, M;
vector<string> grid;
vector<int> comp;
vector<int> parent;
vector<ll> f;

int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

int main() {
    scanf("%d %d", &N, &M);
    grid.resize(N + 1);
    for (int i = 1; i <= N; i++) {
        char buf[1005];
        scanf("%s", buf);
        grid[i] = string(buf);
    }
    int total = (N + 1) * (M + 1);
    comp.assign(total, -1);
    parent.assign(total, 0);
    f.assign(total, 1);

    vector<vector<int>> comps;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int i = 1; i <= N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] != '.' || comp[i * M + j] != -1) continue;
            int cid = (int)comps.size();
            vector<int> cells;
            queue<int> q;
            int st = i * M + j;
            comp[st] = cid; q.push(st);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                cells.push_back(u);
                int x = u / M, y = u % M;
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 1 || nx > N || ny < 0 || ny >= M) continue;
                    int v = nx * M + ny;
                    if (grid[nx][ny] == '.' && comp[v] == -1) {
                        comp[v] = cid; q.push(v);
                    }
                }
            }
            comps.push_back(cells);
        }
    }

    ll ans = 1;
    for (int cid = 0; cid < (int)comps.size(); cid++) {
        for (int u : comps[cid]) { parent[u] = u; f[u] = 1; }
        set<int> rows;
        for (int u : comps[cid]) rows.insert(u / M);
        for (auto it = rows.rbegin(); it != rows.rend(); ++it) {
            int i = *it;
            for (int j = 0; j + 1 < M; j++) {
                int u = i * M + j, v = i * M + j + 1;
                if (comp[u] == cid && comp[v] == cid) {
                    int ru = find(u), rv = find(v);
                    if (ru != rv) parent[ru] = rv;
                }
            }
            for (int j = 0; j < M; j++) {
                int u = i * M + j;
                if (comp[u] != cid) continue;
                int v = (i + 1) * M + j;
                if (i + 1 <= N && comp[v] == cid) {
                    int ru = find(u), rv = find(v);
                    if (ru != rv) {
                        ll prod = f[ru] * f[rv] % MOD;
                        parent[ru] = rv;
                        f[rv] = prod;
                    }
                }
            }
            set<int> seenRoot;
            for (int j = 0; j < M; j++) {
                int u = i * M + j;
                if (comp[u] != cid) continue;
                int r = find(u);
                if (seenRoot.insert(r).second) {
                    f[r] = (f[r] + 1) % MOD;
                }
            }
        }
        int root = find(comps[cid][0]);
        ans = ans * f[root] % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(NM alpha(NM)), Memory: O(NM)
