#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int N, C;
vector<vector<pair<int,int>>> compEdges;
long long mat[17][17];
long long ans;

long long modpow(long long a, long long e) {
    long long r = 1 % MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long determinant(int n) {
    long long a[17][17];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = ((mat[i][j] % MOD) + MOD) % MOD;
    long long det = 1;
    for (int col = 0; col < n; col++) {
        int piv = -1;
        for (int r = col; r < n; r++) {
            if (a[r][col] != 0) { piv = r; break; }
        }
        if (piv == -1) return 0;
        if (piv != col) {
            for (int j = col; j < n; j++) swap(a[col][j], a[piv][j]);
            det = (MOD - det) % MOD;
        }
        det = det * a[col][col] % MOD;
        long long inv = modpow(a[col][col], MOD - 2);
        for (int r = col + 1; r < n; r++) {
            if (a[r][col] == 0) continue;
            long long f = a[r][col] * inv % MOD;
            for (int j = col; j < n; j++) {
                a[r][j] = (a[r][j] - f * a[col][j]) % MOD;
                if (a[r][j] < 0) a[r][j] += MOD;
            }
        }
    }
    return det;
}

void addComp(int idx, int sign) {
    for (size_t e = 0; e < compEdges[idx].size(); e++) {
        int u = compEdges[idx][e].first;
        int v = compEdges[idx][e].second;
        if (u == N - 1 || v == N - 1) {
            int w = (u == N - 1) ? v : u;
            mat[w][w] += sign;
        } else {
            mat[u][u] += sign;
            mat[v][v] += sign;
            mat[u][v] -= sign;
            mat[v][u] -= sign;
        }
    }
}

void dfs(int idx, int parity) {
    if (idx == C) {
        int n = N - 1;
        if (n == 0) {
            long long ways = (parity & 1) ? (MOD - 1) : 1;
            ans = (ans + ways) % MOD;
            return;
        }
        long long d = determinant(n);
        if ((parity ^ (C & 1)) & 1) ans = (ans - d + MOD) % MOD;
        else ans = (ans + d) % MOD;
        return;
    }
    dfs(idx + 1, parity);
    addComp(idx, 1);
    dfs(idx + 1, parity ^ 1);
    addComp(idx, -1);
}

int main() {
    if (!(cin >> N)) return 0;
    C = N - 1;
    compEdges.assign(max(C, 0), {});
    for (int i = 0; i < C; i++) {
        int m; cin >> m;
        for (int j = 0; j < m; j++) {
            int u, v; cin >> u >> v;
            --u; --v;
            if (u == v) continue;
            compEdges[i].push_back(make_pair(u, v));
        }
    }
    if (N == 1) { cout << 1 << "\n"; return 0; }
    memset(mat, 0, sizeof(mat));
    ans = 0;
    dfs(0, 0);
    cout << ans % MOD << "\n";
    return 0;
}
