#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        unsigned long long n;
        cin >> n;
        unsigned long long r = (unsigned long long)sqrtl((long double)n);
        while ((__uint128_t)(r + 1) * (r + 1) <= n) ++r;
        while ((__uint128_t)r * r > n) --r;
        bool square = ((__uint128_t)r * r == n);
        cout << "Case " << tc << ": " << (square ? "Yes" : "No") << '\n';
    }
    return 0;
}
