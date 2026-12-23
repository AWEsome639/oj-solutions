#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    cout.setf(ios::fixed);
    cout << setprecision(6);

    while (T--) {
        long long A, B, C;
        cin >> A >> B >> C;

        long double a = (long double)A;
        long double b = (long double)B;
        long double c = (long double)C;

        // Since |B * sin(x)| <= B, the root lies in this interval.
        long double lo = (c - b) / a;
        long double hi = (c + b) / a;

        for (int it = 0; it < 120; ++it) {
            long double mid = (lo + hi) / 2.0L;
            long double value = a * mid + b * sin(mid) - c;

            if (value < 0.0L) {
                lo = mid;
            } else {
                hi = mid;
            }
        }

        long double ans = (lo + hi) / 2.0L;

        // Avoid printing "-0.000000".
        if (ans > -5e-7L && ans < 5e-7L) ans = 0.0L;

        cout << ans << '\n';
    }

    return 0;
}
