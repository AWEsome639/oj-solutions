#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
struct Ring { long long a, b; };
Ring add(Ring x, Ring y) { return {(x.a + y.a) % MOD, (x.b + y.b) % MOD}; }
Ring sub(Ring x, Ring y) { return {(x.a - y.a + MOD) % MOD, (x.b - y.b + MOD) % MOD}; }
Ring mul(Ring x, Ring y) {
    long long a = (x.a * y.a % MOD - x.b * y.b % MOD + MOD) % MOD;
    long long b = (x.a * y.b % MOD + x.b * y.a % MOD - x.b * y.b % MOD + MOD) % MOD;
    return {a, b};
}
bool isZero(Ring x) { return x.a == 0 && x.b == 0; }
Ring inv(Ring x) {
    long long norm = (x.a * x.a % MOD - x.a * x.b % MOD + x.b * x.b % MOD + MOD) % MOD;
    long long invn = 1, e = MOD - 2, base = norm;
    while (e) { if (e & 1) invn = invn * base % MOD; base = base * base % MOD; e >>= 1; }
    Ring c = {(x.a - x.b + MOD) % MOD, (MOD - x.b) % MOD};
    return {c.a * invn % MOD, c.b * invn % MOD};
}
int N, M;
struct Edge { int u, v, c; };
vector<Edge> edges;
long long modpow(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
long long detPlain() {
    int sz = N - 1;
    vector<vector<long long>> L(N, vector<long long>(N, 0));
    for (auto &e : edges) {
        L[e.u][e.u] = (L[e.u][e.u] + 1) % MOD;
        L[e.v][e.v] = (L[e.v][e.v] + 1) % MOD;
        L[e.u][e.v] = (L[e.u][e.v] - 1 + MOD) % MOD;
        L[e.v][e.u] = (L[e.v][e.u] - 1 + MOD) % MOD;
    }
    vector<vector<long long>> A(sz, vector<long long>(sz, 0));
    int oi = 0;
    for (int u = 0; u < N; u++) {
        if (u == N - 1) continue;
        int oj = 0;
        for (int v = 0; v < N; v++) {
            if (v == N - 1) continue;
            A[oi][oj] = L[u][v]; oj++;
        }
        oi++;
    }
    long long det = 1;
    for (int i = 0; i < sz; i++) {
        int piv = -1;
        for (int r = i; r < sz; r++) if (A[r][i]) { piv = r; break; }
        if (piv < 0) return 0;
        if (piv != i) { swap(A[piv], A[i]); det = (MOD - det) % MOD; }
        det = det * A[i][i] % MOD;
        long long invp = modpow(A[i][i], MOD - 2);
        for (int j = i + 1; j < sz; j++) A[i][j] = A[i][j] * invp % MOD;
        A[i][i] = 1;
        for (int r = i + 1; r < sz; r++) {
            long long f = A[r][i];
            for (int j = i; j < sz; j++) A[r][j] = (A[r][j] - f * A[i][j] % MOD + MOD) % MOD;
        }
    }
    return det;
}
Ring detRing(int place) {
    int sz = N - 1;
    vector<vector<Ring>> L(N, vector<Ring>(N, {0, 0}));
    for (auto &e : edges) {
        int d = (e.c / place) % 3;
        Ring w;
        if (d == 0) w = {1, 0};
        else if (d == 1) w = {0, 1};
        else w = {MOD - 1, MOD - 1};
        L[e.u][e.u] = add(L[e.u][e.u], w);
        L[e.v][e.v] = add(L[e.v][e.v], w);
        L[e.u][e.v] = sub(L[e.u][e.v], w);
        L[e.v][e.u] = sub(L[e.v][e.u], w);
    }
    vector<vector<Ring>> A(sz, vector<Ring>(sz, {0, 0}));
    int oi = 0;
    for (int u = 0; u < N; u++) {
        if (u == N - 1) continue;
        int oj = 0;
        for (int v = 0; v < N; v++) {
            if (v == N - 1) continue;
            A[oi][oj] = L[u][v]; oj++;
        }
        oi++;
    }
    Ring det = {1, 0};
    for (int i = 0; i < sz; i++) {
        int piv = -1;
        for (int r = i; r < sz; r++) if (!isZero(A[r][i])) { piv = r; break; }
        if (piv < 0) return {0, 0};
        if (piv != i) { swap(A[piv], A[i]); det = sub({0, 0}, det); }
        Ring p = A[i][i];
        det = mul(det, p);
        Ring ip = inv(p);
        for (int j = i + 1; j < sz; j++) A[i][j] = mul(A[i][j], ip);
        A[i][i] = {1, 0};
        for (int r = i + 1; r < sz; r++) {
            Ring f = A[r][i];
            for (int j = i; j < sz; j++) A[r][j] = sub(A[r][j], mul(f, A[i][j]));
        }
    }
    return det;
}
int main() {
    if (freopen("sum.in", "r", stdin) == NULL) return 0;
    freopen("sum.out", "w", stdout);
    if (scanf("%d %d", &N, &M) != 2) return 0;
    edges.resize(M);
    for (int i = 0; i < M; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].c);
        edges[i].u--; edges[i].v--;
    }
    if (N <= 1) { printf("0\n"); return 0; }
    long long Ntrees = detPlain();
    long long ans = 0;
    long long pow3 = 1;
    for (int place = 1; place <= 10000; place *= 3) {
        Ring D = detRing(place);
        long long A = D.a, B = D.b;
        long long c2 = ((Ntrees - A - B) % MOD + MOD) % MOD;
        c2 = c2 * modpow(3, MOD - 2) % MOD;
        long long c1 = (B + c2) % MOD;
        long long contrib = (c1 + 2 * c2) % MOD;
        ans = (ans + contrib * pow3) % MOD;
        pow3 = pow3 * 3 % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(D * n^3), Memory: O(n^2)
