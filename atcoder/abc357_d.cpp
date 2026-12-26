#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 998244353;

ll mod_mul(ll a, ll b) {
    return (a % MOD) * (b % MOD) % MOD;
}

ll mod_add(ll a, ll b) {
    return (a % MOD + b % MOD) % MOD;
}

ll mod_pow(ll base, ll exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) {
            result = mod_mul(result, base);
        }
        base = mod_mul(base, base);
        exp >>= 1;
    }
    return result;
}

int main() {
    ll N;
    cin >> N;
    
    // Count digits of N
    ll digits = 0;
    ll temp = N;
    while (temp > 0) {
        digits++;
        temp /= 10;
    }
    
    // V_N = N * (10^(d*(N-1)) + 10^(d*(N-2)) + ... + 10^0)
    // where d = number of digits of N
    // This is a geometric series: N * (10^(d*N) - 1) / (10^d - 1)
    
    ll d = digits;
    
    // Compute 10^d mod MOD
    ll pow10d = mod_pow(10, d);
    
    // Compute 10^(d*N) mod MOD
    // d*N might overflow ll, so we need to be careful
    // We can compute 10^(d*N) = (10^d)^N
    ll pow10dN = mod_pow(pow10d, N);
    
    // Compute numerator: 10^(d*N) - 1
    ll numerator = mod_add(pow10dN, MOD - 1);
    
    // Compute denominator: 10^d - 1
    ll denominator = mod_add(pow10d, MOD - 1);
    
    // Compute modular inverse of denominator
    ll inv_denom = mod_pow(denominator, MOD - 2);
    
    // Compute geometric series sum
    ll geo_sum = mod_mul(numerator, inv_denom);
    
    // Result = N * geo_sum mod MOD
    ll result = mod_mul(N % MOD, geo_sum);
    
    cout << result << endl;
    
    return 0;
}
