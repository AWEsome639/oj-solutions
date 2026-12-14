#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const long long INV2 = (MOD + 1) / 2;

int main() {
    long long N, M;
    scanf("%lld %lld", &N, &M);
    long long nm = (N % MOD) * (M % MOD) % MOD;
    long long a = (N - 1) % MOD;
    long long b = (M - 1) % MOD;
    long long A = a * b % MOD;
    bool odd = ((N % 2 == 0) && (M % 2 == 0));
    long long half = odd ? (A + 1) % MOD * INV2 % MOD : A * INV2 % MOD;
    long long ans = (nm - half % MOD + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}

// Time: O(1), Memory: O(1)
