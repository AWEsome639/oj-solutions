#include <bits/stdc++.h>
using namespace std;

// ABC195 B: every orange weighs in [A,B] grams (real weights allowed), total
// weight is exactly W kilograms = 1000*W grams.  For a fixed positive integer
// number n of oranges, any total in [n*A, n*B] is achievable, so n is feasible
// iff n*A <= 1000W <= n*B, i.e. ceil(1000W/B) <= n <= floor(1000W/A).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B, W;
    cin >> A >> B >> W;
    long long grams = W * 1000;
    long long lo = (grams + B - 1) / B; // minimum oranges
    long long hi = grams / A;           // maximum oranges
    if (lo <= hi) cout << lo << ' ' << hi << '\n';
    else cout << "UNSATISFIABLE\n";
    return 0;
}
