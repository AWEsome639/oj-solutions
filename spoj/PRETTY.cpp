#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, K;
    long long M;
    if (scanf("%d %d %lld", &N, &K, &M) != 3) return 0;
    if (M == 1) { printf("0\n"); return 0; }
    vector<int> divs;
    for (int d = 1; 1LL * d * d <= K; ++d) {
        if (K % d == 0) {
            divs.push_back(d);
            if (d != K / d) divs.push_back(K / d);
        }
    }
    sort(divs.begin(), divs.end());
    int base = 1;
    while (base < N) base <<= 1;
    vector<long long> seg(2 * base, 1 % M);
    for (int i = 1; i <= N; ++i) seg[base + i - 1] = i % M;
    for (int i = base - 1; i >= 1; --i) seg[i] = seg[2 * i] * seg[2 * i + 1] % M;
    auto query = [&](int l, int r) -> long long {
        if (l > r) return 1 % M;
        long long resL = 1 % M, resR = 1 % M;
        int L = base + l - 1, R = base + r - 1;
        while (L <= R) {
            if (L & 1) resL = resL * seg[L++] % M;
            if (!(R & 1)) resR = seg[R--] * resR % M;
            L >>= 1; R >>= 1;
        }
        return resL * resR % M;
    };
    vector<long long> dp(N + 1, 0);
    dp[0] = 1 % M;
    for (int n = 1; n <= N; ++n) {
        long long total = 0;
        for (int d : divs) {
            if (d > n) break;
            long long prod = query(n - d + 1, n - 1);
            long long term = dp[n - d] * prod % M;
            total += term;
            if (total >= M) total -= M;
        }
        dp[n] = total % M;
    }
    printf("%lld\n", dp[N] % M);
    return 0;
}
