#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd_ll(ll a, ll b) {
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        ll n, k;
        cin >> n >> k;

        // Number of ways is C(n - 1, k - 1).
        ll N = n - 1;
        ll r = k - 1;
        if (r > N - r) r = N - r;

        ll result = 1;

        for (ll i = 1; i <= r; ++i) {
            ll num = N - r + i;
            ll den = i;

            // Cancel factors to avoid overflow in intermediate products.
            ll g = gcd_ll(num, den);
            num /= g;
            den /= g;

            g = gcd_ll(result, den);
            result /= g;
            den /= g;

            result *= num;
        }

        cout << result << '\n';
    }

    return 0;
}
