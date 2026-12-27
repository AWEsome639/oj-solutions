#include <bits/stdc++.h>
using namespace std;

// Function to compute the minimal possible maximal ratio for rectangle w x h, split into n pieces
double solve(double w, double h, int n) {
    // Base case: only one piece, ratio is max(w/h, h/w)
    if (n == 1) {
        return max(w / h, h / w);
    }
    double res = 1e18;
    // Try all possible splits: cut along width or height
    for (int k = 1; k <= n - 1; ++k) {
        // Cut along width: vertical cut
        double w1 = w * k / n;
        double w2 = w * (n - k) / n;
        // First piece: k pieces in w1 x h
        // Second piece: n-k pieces in w2 x h
        double r1 = solve(w1, h, k);
        double r2 = solve(w2, h, n - k);
        res = min(res, max(r1, r2));
        // Cut along height: horizontal cut
        double h1 = h * k / n;
        double h2 = h * (n - k) / n;
        double r3 = solve(w, h1, k);
        double r4 = solve(w, h2, n - k);
        res = min(res, max(r3, r4));
    }
    return res;
}

int main() {
    int x, y, n;
    cin >> x >> y >> n;
    double ans = solve((double)x, (double)y, n);
    cout << fixed << setprecision(6) << ans << endl;
    return 0;
}
