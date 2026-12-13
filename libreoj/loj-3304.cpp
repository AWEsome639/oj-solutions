#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long power(long long a, long long b, long long mod) {
    long long r = 1;
    a %= mod;
    while (b) {
        if (b & 1) r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}

long long gauss(vector<vector<long long>> a, int s, vector<vector<long long>> &inv) {
    vector<vector<long long>> aug(s, vector<long long>(2 * s, 0));
    for (int i = 0; i < s; ++i) {
        for (int j = 0; j < s; ++j) aug[i][j] = a[i][j];
        aug[i][s + i] = 1;
    }
    long long det = 1;
    for (int col = 0; col < s; ++col) {
        int piv = -1;
        for (int row = col; row < s; ++row)
            if (aug[row][col] != 0) { piv = row; break; }
        if (piv == -1) return 0;
        if (piv != col) { swap(aug[piv], aug[col]); det = (MOD - det) % MOD; }
        long long invp = power(aug[col][col], MOD - 2, MOD);
        det = det * aug[col][col] % MOD;
        for (int j = col; j < 2 * s; ++j)
            aug[col][j] = aug[col][j] * invp % MOD;
        for (int row = 0; row < s; ++row) {
            if (row == col) continue;
            long long f = aug[row][col];
            if (f == 0) continue;
            for (int j = col; j < 2 * s; ++j)
                aug[row][j] = (aug[row][j] - f * aug[col][j] % MOD + MOD) % MOD;
        }
    }
    inv.assign(s, vector<long long>(s, 0));
    for (int i = 0; i < s; ++i)
        for (int j = 0; j < s; ++j)
            inv[i][j] = aug[i][s + j];
    return det;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> eu(m), ev(m), ew(m);
    int maxW = 0;
    set<int> ds;
    for (int i = 0; i < m; ++i) {
        cin >> eu[i] >> ev[i] >> ew[i];
        --eu[i]; --ev[i];
        maxW = max(maxW, ew[i]);
        for (int d = 1; d * d <= ew[i]; ++d) {
            if (ew[i] % d == 0) {
                ds.insert(d);
                ds.insert(ew[i] / d);
            }
        }
    }
    vector<int> phi(maxW + 1);
    for (int i = 0; i <= maxW; ++i) phi[i] = i;
    for (int p = 2; p <= maxW; ++p) {
        if (phi[p] == p) {
            for (int j = p; j <= maxW; j += p)
                phi[j] -= phi[j] / p;
        }
    }

    long long ans = 0;
    int s = n - 1;
    for (int d : ds) {
        vector<vector<long long>> M(s, vector<long long>(s, 0));
        vector<vector<long long>> D(s, vector<long long>(s, 0));
        for (int e = 0; e < m; ++e) {
            if (ew[e] % d != 0) continue;
            int u = eu[e], v = ev[e];
            long long w = ew[e];
            if (u < s) { M[u][u] += 1; D[u][u] += w; }
            if (v < s) { M[v][v] += 1; D[v][v] += w; }
            if (u < s && v < s) {
                M[u][v] -= 1; M[v][u] -= 1;
                D[u][v] -= w; D[v][u] -= w;
            }
        }
        for (int i = 0; i < s; ++i)
            for (int j = 0; j < s; ++j) {
                M[i][j] %= MOD; if (M[i][j] < 0) M[i][j] += MOD;
                D[i][j] %= MOD; if (D[i][j] < 0) D[i][j] += MOD;
            }
        vector<vector<long long>> inv;
        long long det = gauss(M, s, inv);
        if (det == 0) continue;
        long long trace = 0;
        for (int i = 0; i < s; ++i)
            for (int j = 0; j < s; ++j)
                trace = (trace + inv[i][j] * D[j][i]) % MOD;
        long long A = det * trace % MOD;
        ans = (ans + (long long)phi[d] * A) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(D n^3), Memory: O(n^2)
