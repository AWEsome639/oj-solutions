#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 i128;
static ull gcdull(ull a, ull b) { while (b) { ull t = a % b; a = b; b = t; } return a; }
static bool isSquare(ull n) {
    ull r = (ull)sqrtl((long double)n);
    while ((i128)(r + 1) * (r + 1) <= (i128)n) ++r;
    while ((i128)r * r > (i128)n) --r;
    return (i128)r * r == (i128)n;
}
static bool squareFree(ull n, const vector<int> &primes) {
    for (int p : primes) {
        ull pp = (ull)p * (ull)p;
        if (pp > n) break;
        if (n % (ull)p == 0) {
            n /= (ull)p;
            if (n % (ull)p == 0) return false;
        }
    }
    if (n <= 1) return true;
    return !isSquare(n);
}
int main() {
    const int LIM = 1000000;
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((long long)i * i <= LIM)
                for (long long j = (long long)i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ull a, b;
        scanf("%llu %llu", &a, &b);
        bool ok = (gcdull(a, b) == 1) && squareFree(a, primes) && squareFree(b, primes);
        out += ok ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
