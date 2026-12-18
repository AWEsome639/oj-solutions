#include <bits/stdc++.h>
using namespace std;

// floor(sqrt(n)) for n up to about 5e18, pure integer binary search
static unsigned long long isqrt_u64(unsigned long long n) {
    unsigned long long lo = 0, hi = 3037000500ULL; // hi > sqrt(ULLONG_MAX)
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= (unsigned __int128)n) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    long long a, b;
    if (!(cin >> a >> b)) return 0;
    if (a > b) swap(a, b);

    unsigned long long k = (unsigned long long)(b - a);

    // Cold positions: (floor(k*phi), floor(k*phi)+k).
    // floor(k*phi) = (k + floor(sqrt(5*k*k))) / 2, all in exact integers.
    unsigned long long s = isqrt_u64(5ULL * k * k);
    unsigned long long x = (k + s) / 2;

    // x == a means we start from a losing position
    cout << (x == (unsigned long long)a ? 0 : 1) << "\n";
    return 0;
}
