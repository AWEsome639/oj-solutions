#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    int M = 1 << K;
    vector<int> A(N), cnt(M, 0);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        cnt[A[i]]++;
    }
    vector<int> pc(M, 0);
    for (int m = 1; m < M; ++m) pc[m] = pc[m >> 1] + (m & 1);

    vector<int> inv(K + 1, 0);
    inv[1] = 1;
    for (int i = 2; i <= K; ++i)
        inv[i] = MOD - (long long)(MOD / i) * inv[MOD % i] % MOD;

    vector<int> f(M, 0);
    for (int m = 1; m < M; ++m) f[m] = inv[pc[m]];

    auto subsetSum = [&](vector<int>& C) {
        for (int b = 0; b < K; ++b)
            for (int i = 0; i < M; ++i)
                if ((i >> b) & 1) {
                    C[i] += C[i ^ (1 << b)];
                    if (C[i] >= MOD) C[i] -= MOD;
                }
    };
    auto supersetSum = [&](vector<int>& C) {
        for (int b = 0; b < K; ++b)
            for (int i = 0; i < M; ++i)
                if (!((i >> b) & 1)) {
                    C[i] += C[i ^ (1 << b)];
                    if (C[i] >= MOD) C[i] -= MOD;
                }
    };
    auto inverseSupersetSum = [&](vector<int>& C) {
        for (int b = K - 1; b >= 0; --b)
            for (int i = 0; i < M; ++i)
                if (!((i >> b) & 1)) {
                    C[i] -= C[i ^ (1 << b)];
                    if (C[i] < 0) C[i] += MOD;
                }
    };

    vector<int> g = f;
    inverseSupersetSum(g);

    vector<int> one = cnt;
    subsetSum(one);
    for (int i = 0; i < M; ++i) one[i] = (long long)one[i] * g[i] % MOD;
    supersetSum(one);

    vector<int> sc(M, 0);
    for (int i = 0; i < M; ++i) sc[i] = (long long)cnt[i] * pc[i] % MOD;
    subsetSum(sc);
    for (int i = 0; i < M; ++i) sc[i] = (long long)sc[i] * g[i] % MOD;
    supersetSum(sc);

    for (int x : A) {
        long long ans = (long long)one[x] * pc[x] % MOD + sc[x] - N;
        ans %= MOD;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }
    return 0;
}
// Time: O(K 2^K + N), Memory: O(2^K)
