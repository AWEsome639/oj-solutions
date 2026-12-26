#include <bits/stdc++.h>
using namespace std;

// ABC198 C: one step moves exactly distance R.
// - exactly distance R: 1 step;
// - distance < R: cannot do it in 1 step, 2 steps always suffice;
// - distance > R: k steps can reach any point at distance <= k*R and nothing
//   farther, so answer is the smallest k with (kR)^2 >= X^2+Y^2.
// All arithmetic is exact integer (long long); no floating point.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long R, X, Y;
    if (!(cin >> R >> X >> Y)) return 0;
    long long D = X * X + Y * Y;
    long long R2 = R * R;
    if (D == R2) { cout << 1 << '\n'; return 0; }
    if (D < R2) { cout << 2 << '\n'; return 0; }
    long long lo = 2, hi = D / R2 + 2;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        long long len = mid * R;
        if (len * len >= D) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
