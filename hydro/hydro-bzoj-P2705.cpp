#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull n;
    if (!(cin >> n)) return 0;
    if (n == 0) { cout << 0 << "\n"; return 0; }
    ull x = n;
    ull ans = 1;
    for (ull p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p != 0) continue;
        int a = 0;
        ull pk = 1;
        while (x % p == 0) {
            x /= p;
            a++;
            if (a > 1) pk *= p;
        }
        // p^{a-1} * (p + a*(p-1))
        ull factor = pk * (p + (ull)a * (p - 1));
        ans *= factor;
    }
    if (x > 1) {
        ans *= (2ULL * x - 1ULL);
    }
    cout << ans << "\n";
    return 0;
}
