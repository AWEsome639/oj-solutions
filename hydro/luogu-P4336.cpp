#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int n, K;
int eu[300], ev[300], emask[300], E;
int pcnt[1 << 16];

long long A[17][17];

long long pw(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// Determinant of A[0..k-1][0..k-1] modulo MOD, A is modified.
long long determinant(int k) {
    long long det = 1;
    for (int i = 0; i < k; i++) {
        int piv = -1;
        for (int r = i; r < k; r++) {
            if (A[r][i] != 0) { piv = r; break; }
        }
        if (piv == -1) return 0;
        if (piv != i) {
            for (int c = 0; c < k; c++) swap(A[i][c], A[piv][c]);
            det = (MOD - det) % MOD;
        }
        long long inv = pw(A[i][i], MOD - 2);
        det = det * A[i][i] % MOD;
        for (int r = i + 1; r < k; r++) {
            if (A[r][i] == 0) continue;
            long long f = A[r][i] * inv % MOD;
            for (int c = i; c < k; c++) {
                A[r][c] = (A[r][c] - f * A[i][c]) % MOD;
                if (A[r][c] < 0) A[r][c] += MOD;
            }
        }
    }
    return det;
}

int par[20];
int Find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    K = n - 1;

    map<pair<int, int>, int> idx;
    E = 0;
    for (int i = 0; i < K; i++) {
        int m;
        if (scanf("%d", &m) != 1) return 0;
        for (int j = 0; j < m; j++) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (u > v) swap(u, v);
            if (u == v) continue;
            map<pair<int, int>, int>::iterator it = idx.find(make_pair(u, v));
            if (it == idx.end()) {
                idx[make_pair(u, v)] = E;
                eu[E] = u;
                ev[E] = v;
                emask[E] = (1 << i);
                E++;
            } else {
                emask[it->second] |= (1 << i);
            }
        }
    }

    long long ans = 0;
    int full = 1 << K;
    int w[300];

    pcnt[0] = 0;
    for (int i = 1; i < full; i++) pcnt[i] = pcnt[i >> 1] + (i & 1);

    for (int mask = 0; mask < full; mask++) {
        // edge weights = number of chosen companies able to build this edge
        bool any = false;
        for (int e = 0; e < E; e++) {
            w[e] = pcnt[emask[e] & mask];
            if (w[e] > 0) any = true;
        }
        if (!any) continue;

        // connectivity check on the union graph, skip useless masks
        for (int i = 1; i <= n; i++) par[i] = i;
        for (int e = 0; e < E; e++) {
            if (w[e] == 0) continue;
            int a = Find(eu[e]), b = Find(ev[e]);
            if (a != b) par[a] = b;
        }
        int root = Find(1);
        bool conn = true;
        for (int i = 2; i <= n; i++) {
            if (Find(i) != root) { conn = false; break; }
        }
        if (!conn) continue;

        // Kirchhoff matrix of the weighted graph, then delete row/col n
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) A[i][j] = 0;
        for (int e = 0; e < E; e++) {
            if (w[e] == 0) continue;
            int u = eu[e], v = ev[e];
            long long we = w[e] % MOD;
            if (u < n) {
                A[u - 1][u - 1] = (A[u - 1][u - 1] + we) % MOD;
            }
            if (v < n) {
                A[v - 1][v - 1] = (A[v - 1][v - 1] + we) % MOD;
            }
            if (u < n && v < n) {
                A[u - 1][v - 1] = (A[u - 1][v - 1] - we + MOD) % MOD;
                A[v - 1][u - 1] = (A[v - 1][u - 1] - we + MOD) % MOD;
            }
        }

        long long val = determinant(n - 1);
        int pc = pcnt[mask];
        if ((K - pc) & 1) ans = (ans - val + MOD) % MOD;
        else ans = (ans + val) % MOD;
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
