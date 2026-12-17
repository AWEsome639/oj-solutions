#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long double a, b, c, d, L, R;
    if (!(cin >> a >> b >> c >> d >> L >> R)) return 0;

    long double ans;

    if (fabs(a) < 1e-18L) {
        // a == 0: integrand is (c*x + d) / b, a linear function.
        ans = c / (2.0L * b) * (R * R - L * L)
            + d / b * (R - L);
    } else {
        // (c*x + d) / (a*x + b) = c/a + (a*d - b*c) / (a*(a*x + b)).
        ans = c / a * (R - L)
            + (a * d - b * c) / (a * a)
              * (log(fabs(a * R + b)) - log(fabs(a * L + b)));
    }

    // Avoid printing "-0.000000" because of tiny numerical error.
    if (fabs(ans) < 5e-13L) ans = 0.0L;

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}
