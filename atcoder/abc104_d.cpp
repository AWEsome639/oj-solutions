#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
int main() {
    string s;
    if (!(cin >> s)) return 0;
    long long d1 = 0, d2 = 0, d3 = 0, p = 1; // counts of A / AB / ABC, p = 3^(#? so far)
    for (char c : s) {
        if (c == 'A') {
            d1 = (d1 + p) % MOD;
        } else if (c == 'B') {
            d2 = (d2 + d1) % MOD;
        } else if (c == 'C') {
            d3 = (d3 + d2) % MOD;
        } else {
            long long n1 = (3 * d1 + p) % MOD;
            long long n2 = (3 * d2 + d1) % MOD;
            long long n3 = (3 * d3 + d2) % MOD;
            p = 3 * p % MOD;
            d1 = n1; d2 = n2; d3 = n3;
        }
    }
    printf("%lld\n", d3);
    return 0;
}
