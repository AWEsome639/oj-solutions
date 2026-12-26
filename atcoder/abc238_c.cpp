#include <bits/stdc++.h>
using namespace std;

// Modulo
const long long MOD = 998244353;

// Fast power
long long pow10(int n) {
    long long res = 1;
    while (n--) res *= 10;
    return res;
}

int main() {
    long long N;
    cin >> N;
    long long ans = 0;
    // For each digit length
    for (int d = 1; d <= 18; ++d) {
        long long l = pow10(d - 1);
        long long r = min(N, pow10(d) - 1);
        if (l > N) break;
        long long cnt = r - l + 1;
        // sum of 1+2+...+cnt = cnt*(cnt+1)/2
        long long sum = cnt % MOD * ((cnt + 1) % MOD) % MOD * 499122177 % MOD; // 499122177 = inv(2) mod 998244353
        ans = (ans + sum) % MOD;
    }
    cout << ans << endl;
    return 0;
}
