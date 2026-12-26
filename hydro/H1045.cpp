#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;

static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n == 1) {
        for (int i = 0; i < m; i++) { int a, b; ll c; scanf("%d %d %lld", &a, &b, &c); }
        printf("1\n");
        return 0;
    }
    int N = n - 1;
    vector<vector<ll> > mat(N, vector<ll>(N, 0));
    for (int i = 0; i < m; i++) {
        int a, b; ll c;
        scanf("%d %d %lld", &a, &b, &c);
        --a; --b;
        if (a == b || b == 0) continue;
        c %= MOD;
        int r = b - 1;
        mat[r][r] += c;
        if (mat[r][r] >= MOD) mat[r][r] -= MOD;
        if (a != 0) {
            int col = a - 1;
            mat[r][col] -= c;
            if (mat[r][col] < 0) mat[r][col] += MOD;
        }
    }
    ll det = 1;
    for (int i = 0; i < N; i++) {
        int piv = i;
        while (piv < N && mat[piv][i] == 0) piv++;
        if (piv == N) { det = 0; break; }
        if (piv != i) {
            swap(mat[piv], mat[i]);
            det = (MOD - det) % MOD;
        }
        ll pv = mat[i][i];
        det = det * pv % MOD;
        ll inv = modpow(pv, MOD - 2);
        for (int j = i + 1; j < N; j++) {
            if (mat[j][i] == 0) continue;
            ll factor = mat[j][i] * inv % MOD;
            for (int k = i; k < N; k++) {
                mat[j][k] = (mat[j][k] - factor * mat[i][k]) % MOD;
                if (mat[j][k] < 0) mat[j][k] += MOD;
            }
        }
    }
    printf("%lld\n", det % MOD);
    return 0;
}
