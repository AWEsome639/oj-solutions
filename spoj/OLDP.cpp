#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // set output precision
    cout << fixed << setprecision(3);

    int T;
    cin >> T;
    // use long double for higher precision
    const long double pi = acosl(-1.0L);

    while (T--) {
        long double S, L, R;
        cin >> S >> L >> R;
        long double V = 2.0L * S * R + (pi / 2.0L) * L * R * R + (4.0L / 3.0L) * pi * R * R * R;
        cout << V << '\n';
    }
    return 0;
}
