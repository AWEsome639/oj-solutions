#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    long double D, L, HA, HB, ERRDIST;
    cin >> D >> L >> HA >> HB >> ERRDIST;

    const long double PI = acosl(-1.0L);

    for (int tc = 1; tc <= N; ++tc) {
        long double alpha, beta, gamma, delta;
        cin >> alpha >> beta >> gamma >> delta;

        if (!(alpha > 0 && alpha < 90 &&
              beta > 0 && beta < 90 &&
              gamma > 0 && gamma < 90 &&
              delta > 90 && delta < 180)) {
            cout << tc << " DISQUALIFIED\n";
            continue;
        }

        long double p = tanl(gamma * PI / 180.0L);
        long double q = tanl((180.0L - delta) * PI / 180.0L);

        long double x = D * q / (p + q);
        long double y = p * x;

        long double ra = sqrtl(x * x + y * y);
        long double rb = sqrtl((D - x) * (D - x) + y * y);

        long double za = HA + ra * tanl(alpha * PI / 180.0L);
        long double zb = HB + rb * tanl(beta * PI / 180.0L);

        if (fabsl(za - zb) > ERRDIST) {
            cout << tc << " ERROR\n";
        } else {
            long long height = (long long)floorl((za + zb) * 0.5L + 0.5L);
            cout << tc << " " << height << "\n";
        }
    }

    return 0;
}
