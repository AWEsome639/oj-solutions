#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(6);
    while (T--) {
        long double S;
        cin >> S;
        long double H = S / 2.0L;
        long double r = sqrtl(H);
        if (r > H) r = H;
        long double areaPart = 2.0L * (r * r * r / 3.0L + H * r);
        long double areaFull = 2.0L * (H - r) * (2.0L * H);
        long double total = 4.0L * H * H;
        long double prob = (areaPart + areaFull) / total;
        cout << (double)prob << '\n';
    }
    return 0;
}
