#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD = 1111111111LL;
int m;
static ll A[105][105], B[105][105], C[105][105];
void mul(ll X[105][105], ll Y[105][105], ll Z[105][105]) {
    static ll tmp[105][105];
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) tmp[i][j] = 0;
    for (int i = 0; i < m; i++) {
        for (int k = 0; k < m; k++) {
            if (!X[i][k]) continue;
            ll xik = X[i][k];
            for (int j = 0; j < m; j++) {
                if (!Y[k][j]) continue;
                tmp[i][j] = (tmp[i][j] + xik * Y[k][j]) % MOD;
            }
        }
    }
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) Z[i][j] = tmp[i][j];
}
int main() {
    long long n; int d;
    if (scanf("%lld %d", &n, &d) != 2) return 0;
    vector<ll> c(d + 1);
    for (int i = 0; i <= d; i++) scanf("%lld", &c[i]);
    if (n == 0) { printf("1\n"); return 0; }
    // a_k: binomial basis coefficients, a_k = sum_i c_i * S(i,k)  (Stirling 2nd kind)
    vector<ll> a(d + 1, 0);
    // compute P(0..d)
    vector<ll> P(d + 1, 0);
    for (int x = 0; x <= d; x++) {
        ll v = 0; ll pw = 1;
        for (int i = 0; i <= d; i++) { v = (v + c[i] % MOD * pw) % MOD; pw = pw * (ll)x % MOD; }
        P[x] = v;
    }
    for (int k = 0; k <= d; k++) {
        // a_k = forward differences
        vector<ll> cur(P);
        for (int t = 0; t < k; t++) {
            for (int i = 0; i + 1 < (int)cur.size(); i++) cur[i] = (cur[i + 1] - cur[i] % MOD + MOD) % MOD;
            cur.pop_back();
        }
        a[k] = cur[0] % MOD;
    }
    m = d + 3;
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) A[i][j] = 0;
    // row 0
    A[0][0] = 1; A[0][1] = 1;
    for (int k = 0; k <= d; k++) {
        ll coef = a[k];
        if (k + 1 <= d) coef = (coef + a[k + 1]) % MOD;
        A[0][2 + k] = (A[0][2 + k] + coef) % MOD;
    }
    A[1][0] = 1;
    for (int k = 0; k <= d; k++) {
        A[2 + k][2 + k] = (A[2 + k][2 + k] + 1) % MOD;
        if (k >= 1) A[2 + k][2 + k - 1] = (A[2 + k][2 + k - 1] + 1) % MOD;
    }
    // identity result
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) B[i][j] = (i == j);
    ll e = n;
    while (e > 0) {
        if (e & 1) mul(B, A, B);
        e >>= 1;
        if (e > 0) mul(A, A, A);
    }
    ll P1 = 0;
    for (int i = 0; i <= d; i++) P1 = (P1 + c[i]) % MOD;
    vector<ll> v(m, 0);
    v[0] = 1;
    v[1] = (MOD - P1) % MOD;   // Pib(-1)
    v[2] = 1;                  // C(0,0)
    ll ans = 0;
    for (int j = 0; j < m; j++) ans = (ans + B[0][j] * v[j]) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
