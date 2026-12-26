#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    // For each i, compute its squarefree kernel (product of primes with odd exponent).
    // i*j is a square iff kernel(i) == kernel(j).
    vector<int> kernel(N + 1);
    for (int i = 1; i <= N; i++) {
        int x = i, k = 1;
        for (int p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                int cnt = 0;
                while (x % p == 0) {
                    x /= p;
                    cnt++;
                }
                if (cnt % 2 == 1) k *= p;
            }
        }
        if (x > 1) k *= x;
        kernel[i] = k;
    }
    // Count occurrences of each kernel value.
    unordered_map<int, long long> cnt;
    for (int i = 1; i <= N; i++) {
        cnt[kernel[i]]++;
    }
    long long ans = 0;
    for (auto &kv : cnt) {
        ans += kv.second * kv.second;
    }
    printf("%lld\n", ans);
    return 0;
}
