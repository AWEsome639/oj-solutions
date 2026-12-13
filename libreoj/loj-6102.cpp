#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    int n;
    scanf("%d", &n);
    vector<int> k(n);
    int maxK = 0;
    for (int i = 0; i < n; i++) { scanf("%d", &k[i]); maxK = max(maxK, k[i]); }
    vector<long long> F(maxK + 1, 0);
    F[1] = 1;
    for (int i = 2; i <= maxK; i++) F[i] = (F[i - 1] + F[i - 2]) % MOD;
    vector<int> freq(maxK + 1, 0);
    for (int x : k) freq[x]++;
    vector<char> has(maxK + 1, 0);
    for (int d = 1; d <= maxK; d++) {
        for (int m = d; m <= maxK; m += d) if (freq[m]) { has[d] = 1; break; }
    }
    vector<long long> G(maxK + 1);
    for (int d = 1; d <= maxK; d++) G[d] = F[d];
    for (int e = 1; e <= maxK; e++) {
        if (G[e] == 0) continue;
        long long ie = power(G[e], MOD - 2);
        for (int m = e + e; m <= maxK; m += e) G[m] = G[m] * ie % MOD;
    }
    long long ans = 1;
    for (int d = 1; d <= maxK; d++) if (has[d]) ans = ans * G[d] % MOD;
    printf("%lld\n", ans);
    return 0;
}
// Time: O(K log K), Memory: O(K)
