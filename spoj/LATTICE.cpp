#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 5000;
    long double A = 0.0L, B = 0.0L, C = 0.0L;

    cout << fixed << setprecision(2);

    // n = 1
    cout << 0.00L << "\n";

    for (int n = 2; n <= N; ++n) {
        int nm1 = n - 1;

        // add cells with b = n-1, a = 0..n-1
        for (int a = 0; a <= nm1; ++a) {
            long double dist = sqrt((long double)a * a + (long double)nm1 * nm1);
            long double ca = (a == 0) ? 1.0L : 2.0L;
            long double cb = 2.0L; // b = n-1 > 0
            long double kk = ca * cb * dist;
            A += kk;
            B += kk * (a + nm1);
            C += kk * a * nm1;
        }

        // add cells with a = n-1, b = 0..n-2 (avoid double counting (n-1,n-1))
        for (int b = 0; b <= nm1 - 1; ++b) {
            long double dist = sqrt((long double)nm1 * nm1 + (long double)b * b);
            long double ca = 2.0L; // a = n-1 > 0
            long double cb = (b == 0) ? 1.0L : 2.0L;
            long double kk = ca * cb * dist;
            A += kk;
            B += kk * (nm1 + b);
            C += kk * nm1 * b;
        }

        long double n2 = (long double)n * n;
        long double S = n2 * A - (long double)n * B + C;
        long double f = S / (n2 * n2);

        cout << f << "\n";
    }

    return 0;
}
