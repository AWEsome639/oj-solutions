#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;
const int MAXN = 50000 + 5;

// Euler's totient function
int phi[MAXN];

// Prefix sum of phi
long long phi_sum[MAXN];

// Precompute phi and prefix sums up to MAXN
void precompute_phi(int N) {
    for (int i = 0; i <= N; ++i) phi[i] = i;
    for (int i = 2; i <= N; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= N; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    phi_sum[0] = 0;
    for (int i = 1; i <= N; ++i) {
        phi_sum[i] = phi_sum[i-1] + phi[i];
    }
}

// Compute F(N, M) = sum_{d=1..min(N,M)} phi(d) * floor(N/d) * floor(M/d)
long long F(int N, int M) {
    if (N == 0 || M == 0) return 0;
    if (N > M) swap(N, M);
    long long res = 0;
    int l = 1;
    while (l <= N) {
        int qN = N / l, qM = M / l;
        int rN = N / qN, rM = M / qM;
        int r = min(rN, rM);
        long long sum_phi = phi_sum[r] - phi_sum[l-1];
        long long contrib = sum_phi % MOD * qN % MOD * qM % MOD;
        res = (res + contrib) % MOD;
        l = r + 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    int n, m;
    cin >> n >> m;

    precompute_phi(max(n, m));

    while (T--) {
        int i1, j1, i2, j2;
        cin >> i1 >> j1 >> i2 >> j2;

        long long ans = F(i2, j2);
        ans = (ans - F(i1-1, j2) + MOD) % MOD;
        ans = (ans - F(i2, j1-1) + MOD) % MOD;
        ans = (ans + F(i1-1, j1-1)) % MOD;

        cout << ans << '\n';
    }
    return 0;
}
