#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long double A, B, X, Y;
        cin >> A >> B >> X >> Y;
        long double a = max(A, B);
        long double b = min(A, B);
        long double c = max(X, Y);
        long double d = min(X, Y);
        bool ok = false;
        if (a > c) {
            if (b > d) ok = true;
        } else if (d >= b) {
            ok = false;
        } else {
            long double c2 = c * c;
            long double d2 = d * d;
            long double a2 = a * a;
            long double val = (b * (c2 + d2) - (c2 - d2) * sqrtl(c2 + d2 - a2)) / (2.0L * c * d);
            if (val > a) ok = true;
        }
        if (ok) cout << "Escape is possible.\n";
        else cout << "Box cannot be dropped.\n";
    }
    return 0;
}
