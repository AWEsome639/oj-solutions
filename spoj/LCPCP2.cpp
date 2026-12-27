#include <bits/stdc++.h>
using namespace std;

// Fast modular exponentiation using __int128 for safe multiplication
long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            result = (long long)((__int128)result * base % mod);
        }
        base = (long long)((__int128)base * base % mod);
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        long long b, e, m;
        cin >> b >> e >> m;
        long long ans = mod_pow(b, e, m);
        cout << case_num << ". " << ans << '\n';
    }
    return 0;
}
