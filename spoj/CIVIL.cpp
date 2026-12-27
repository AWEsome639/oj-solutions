#include <bits/stdc++.h>
using namespace std;

int main() {
    while (true) {
        long double h, w, f;
        if (!(cin >> h >> w >> f)) break;
        if (h == 0 && w == 0 && f == 0) break;

        long double t = 0;
        if (f > 1.0L) {
            t = w * w * (f * f - 1.0L) / (16.0L * h);
            if (t > h) t = h;
            if (t < 0) t = 0;
        }
        long long m = (long long)floorl(t * 1000.0L + 0.5L);
        cout << (m / 1000) << '.' << setw(3) << setfill('0') << (m % 1000) << '\n';
    }
    return 0;
}
