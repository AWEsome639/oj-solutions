#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long a, b;
        cin >> a >> b;

        if (a > b) swap(a, b);

        long long d = 0;
        long long x = a, y = b;
        while (x > 0) {
            long long q = y / x;
            long long r = y % x;
            d += (q - 1);
            y = x;
            x = r;
        }

        long long digitsT, digitsW;
        if (d == 0) {
            digitsT = 1;
            digitsW = 1;
        } else {
            long double log2_10 = log10l(2.0L);
            long double valT = (long double)d * log2_10;
            digitsT = (long long)floorl(valT) + 1;
            long double valW = (long double)(d - 1) * log2_10;
            digitsW = (long long)floorl(valW) + 1;
        }

        bool firstWins = false;
        long long ca = a, cb = b;
        int flips = 0;
        while (true) {
            long long q = cb / ca;
            long long r = cb % ca;
            if (q >= 2 || r == 0) {
                firstWins = (flips % 2 == 0);
                break;
            }
            // q == 1 and r > 0
            flips ^= 1;
            cb = ca;
            ca = r;
        }

        long long ans = digitsT + digitsW + (firstWins ? 5 : 6);
        cout << ans << '\n';
    }

    return 0;
}
