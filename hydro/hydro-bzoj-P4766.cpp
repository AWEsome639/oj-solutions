#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
static ull mulmod(ull a, ull b, ull mod) { return (ull)((u128)a * b % mod); }
static ull powmod(ull a, ull e, ull mod) {
    if (mod == 1) return 0;
    ull r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a, mod);
        a = mulmod(a, a, mod);
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull n, m, p;
    if (!(cin >> n >> m >> p)) return 0;
    if (p == 1) { cout << 0 << "\n"; return 0; }
    ull a = powmod(n, m - 1, p);
    ull b = powmod(m, n - 1, p);
    cout << mulmod(a, b, p) << "\n";
    return 0;
}
