#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<double> d(n), s(n);
    double mins = 1e18;
    for (int i = 0; i < n; i++) {
        cin >> d[i] >> s[i];
        mins = min(mins, s[i]);
    }
    auto F = [&](double c) {
        double sum = 0.0;
        for (int i = 0; i < n; i++) sum += d[i] / (s[i] + c);
        return sum;
    };
    double lo = -mins + 1e-9;
    double hi = max(1.0, -mins + 1.0);
    while (F(hi) > t) hi *= 2.0;
    for (int it = 0; it < 100; it++) {
        double mid = (lo + hi) / 2;
        if (F(mid) > t) lo = mid;
        else hi = mid;
    }
    cout << fixed << setprecision(9) << (lo + hi) / 2 << "\n";
    return 0;
}
// Time: O(n log range), Memory: O(n)
