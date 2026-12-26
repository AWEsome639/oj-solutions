#include <bits/stdc++.h>
using namespace std;

int main() {
    long long A, B;
    cin >> A >> B;
    // f(k) = k*B + A/sqrt(k+1), k >= 0 integer
    // The function is convex; find the minimum near the real-valued optimum.
    // Real optimum: derivative B - A/(2*(k+1)^{3/2}) = 0
    // => (k+1)^{3/2} = A/(2B) => k+1 = (A/(2B))^{2/3}
    double best = (double)A; // k = 0
    // Search around the real optimum, with a safe margin.
    double opt = pow((double)A / (2.0 * (double)B), 2.0 / 3.0);
    long long center = (long long)opt;
    // Search a generous range around the optimum to be safe.
    long long lo = max(0LL, center - 1000000);
    long long hi = center + 1000000;
    // Also consider a few very large k just in case (but function grows, so not needed).
    for (long long k = lo; k <= hi; ++k) {
        double val = (double)k * (double)B + (double)A / sqrt((double)(k + 1));
        if (val < best) best = val;
    }
    // Also check k=0 explicitly (already done) and a few small k.
    for (long long k = 0; k <= 1000000 && k < lo; ++k) {
        double val = (double)k * (double)B + (double)A / sqrt((double)(k + 1));
        if (val < best) best = val;
    }
    cout << fixed << setprecision(10) << best << endl;
    return 0;
}
