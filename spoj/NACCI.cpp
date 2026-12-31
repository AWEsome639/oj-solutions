#include <bits/stdc++.h>
using namespace std;

/* N-Nacci: F(0)=0, F(1)=1, ..., F(n-1)=n-1, F(t)=sum of the last n terms.
 * Only the last K (<=8) digits are needed, so everything runs mod 10^K and the
 * state vector [F(t), F(t-1), ..., F(t-n+1)] is advanced by matrix power. */

typedef long long ll;
typedef unsigned long long ull;

int n;
ll mod;

static void matMul(const vector<vector<ll>>& A, const vector<vector<ll>>& B,
                   vector<vector<ll>>& C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = 0;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            if (!A[i][k]) continue;
            ll a = A[i][k];
            for (int j = 0; j < n; j++) {
                C[i][j] = (C[i][j] + a * B[k][j]) % mod;
            }
        }
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int K;
        long long L;
        scanf("%d %d %lld", &n, &K, &L);
        mod = 1;
        for (int i = 0; i < K; i++) mod *= 10;
        if (L <= (long long)n - 1) {
            printf("%lld\n", L % mod);
            continue;
        }
        // companion matrix M for state (F(t), F(t-1), ..., F(t-n+1))
        vector<vector<ll>> M(n, vector<ll>(n, 0)), R(n, vector<ll>(n, 0)), tmp(n, vector<ll>(n, 0));
        for (int j = 0; j < n; j++) M[0][j] = 1 % mod;
        for (int i = 1; i < n; i++) M[i][i - 1] = 1 % mod;
        for (int i = 0; i < n; i++) R[i][i] = 1 % mod;
        long long e = L - (long long)(n - 1);
        while (e > 0) {
            if (e & 1) { matMul(R, M, tmp); R.swap(tmp); }
            e >>= 1;
            if (e) { matMul(M, M, tmp); M.swap(tmp); }
        }
        // base state: F(n-1)=n-1, F(n-2)=n-2, ..., F(0)=0
        ll ans = 0;
        for (int j = 0; j < n; j++) {
            ll base = (ll)(n - 1 - j) % mod;
            ans = (ans + R[0][j] * base) % mod;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
