#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007;

long long inv(long long a) {
    long long b = MOD, x = 1, y = 0;
    while (b) {
        long long q = a / b;
        long long t = b; b = a - q * b; a = t;
        t = y; y = x - q * y; x = t;
    }
    return (x % MOD + MOD) % MOD;
}

long long comb(long long x, int y) {
    if (y < 0 || x < y) return 0;
    long long num = 1, den = 1;
    for (int i = 1; i <= y; i++) {
        num = num * ((x - i + 1) % MOD) % MOD;
        den = den * i % MOD;
    }
    return num * inv(den) % MOD;
}

int n, k;
vector<string> g;
vector<int> depth;
vector<int> cells;
vector<vector<int>> nb;
vector<bool> isF;
vector<int> suffixF;
long long ans = 0;

bool validSel(const vector<int>& sel) {
    int m = (int)sel.size();
    vector<int> comp(m, -1);
    int cc = 0;
    for (int i = 0; i < m; i++) {
        if (comp[i] >= 0) continue;
        queue<int> q; q.push(i); comp[i] = cc;
        while (!q.empty()) {
            int a = q.front(); q.pop();
            for (int b = 0; b < m; b++) {
                if (comp[b] >= 0) continue;
                if (binary_search(nb[sel[a]].begin(), nb[sel[a]].end(), sel[b])) {
                    comp[b] = cc; q.push(b);
                }
            }
        }
        cc++;
    }
    vector<bool> touch(cc, false);
    for (int i = 0; i < m; i++) touch[comp[i]] = touch[comp[i]] || isF[sel[i]];
    for (int c = 0; c < cc; c++) if (!touch[c]) return false;
    return true;
}

void dfs(int idx, int chosen, vector<int>& sel) {
    int rem = k - chosen;
    if (rem == 0) {
        if (validSel(sel)) ans = (ans + 1) % MOD;
        return;
    }
    if (idx == (int)cells.size()) return;
    int left = (int)cells.size() - idx;
    if (rem > left) return;
    if (suffixF[idx] == left) {
        if (validSel(sel)) ans = (ans + comb(left, rem)) % MOD;
        return;
    }
    sel.push_back(idx);
    dfs(idx + 1, chosen + 1, sel);
    sel.pop_back();
    dfs(idx + 1, chosen, sel);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> k;
    g.resize(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    int total = n * n;
    depth.assign(total, -1);
    queue<int> q;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == '#') {
                int id = i * n + j;
                depth[id] = 0; q.push(id);
            }

    int dr[4] = {-1,1,0,0}, dc[4] = {0,0,-1,1};
    while (!q.empty()) {
        int id = q.front(); q.pop();
        int r = id / n, c = id % n;
        if (depth[id] >= k) continue;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
            int nid = nr * n + nc;
            if (g[nr][nc] != '.' || depth[nid] != -1) continue;
            depth[nid] = depth[id] + 1;
            q.push(nid);
        }
    }

    vector<int> fcells, bcells;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int id = i * n + j;
            if (g[i][j] == '.' && depth[id] >= 1 && depth[id] <= k) {
                if (depth[id] == 1) fcells.push_back(id);
                else bcells.push_back(id);
            }
        }
    cells = fcells;
    cells.insert(cells.end(), bcells.begin(), bcells.end());

    int C = (int)cells.size();
    vector<int> local(total, -1);
    for (int u = 0; u < C; u++) local[cells[u]] = u;

    nb.assign(C, {});
    isF.assign(C, false);
    auto nei = [&](int r, int c, int d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n) return -1;
        return local[nr * n + nc];
    };
    for (int u = 0; u < C; u++) {
        int r = cells[u] / n, c = cells[u] % n;
        for (int d = 0; d < 4; d++) {
            int v = nei(r, c, d);
            if (v >= 0) nb[u].push_back(v);
        }
        sort(nb[u].begin(), nb[u].end());
        if (depth[cells[u]] == 1) isF[u] = true;
    }

    suffixF.assign(C + 1, 0);
    for (int i = C - 1; i >= 0; i--)
        suffixF[i] = suffixF[i + 1] + (isF[i] ? 1 : 0);

    vector<int> sel;
    dfs(0, 0, sel);
    cout << ans % MOD << "\n";
    return 0;
}
// Time: O(C(C,k) * k^2), Memory: O(C)
