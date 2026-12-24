#include <bits/stdc++.h>
using namespace std;
int main() {
    const long long MOD = 998244353LL;
    long long v[6];
    for (int i = 0; i < 6; ++i) if (!(cin >> v[i])) return 0;
    long long left = 1, right = 1;
    for (int i = 0; i < 3; ++i) left = left * (v[i] % MOD) % MOD;
    for (int i = 3; i < 6; ++i) right = right * (v[i] % MOD) % MOD;
    cout << (left - right + MOD) % MOD << "\n";
    return 0;
}
