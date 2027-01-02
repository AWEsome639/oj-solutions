#include <bits/stdc++.h>
using namespace std;

// ABC257 E - Addition and Multiplication 2
// Let m = min cost of a single digit and d* = largest digit achieving it.
// With budget N we can afford L = N / m digits; then spend the remainder by
// upgrading digits from the left to the largest digit that still fits.

typedef long long ll;

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    ll C[10];
    for (int i = 1; i <= 9; i++) scanf("%lld", &C[i]);
    ll m = C[1];
    for (int i = 1; i <= 9; i++) m = min(m, C[i]);
    ll L = N / m;
    ll rem = N - L * m;
    string out;
    out.reserve((size_t)L);
    for (ll pos = 0; pos < L; pos++) {
        for (int d = 9; d >= 1; d--) {
            if (C[d] - m <= rem) {
                out.push_back((char)('0' + d));
                rem -= C[d] - m;
                break;
            }
        }
    }
    printf("%s\n", out.c_str());
    return 0;
}
