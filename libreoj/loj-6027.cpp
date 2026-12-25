#include <bits/stdc++.h>
using namespace std;

// LOJ 6027 / "from CommonAnts" Prime Counting I
// Count primes p with 2 <= p <= n and p mod 4 == 1.
// n up to 3e10.
//
// We run the O(n^{3/4}/log n) combinatorial prime-counting sieve (Lucy_Hedgehog)
// on all distinct values v = floor(n / i), keeping two counters per v:
//   c1[v] = number of odd m in [5, v], m == 1 (mod 4), surviving the sieve
//   c3[v] = number of odd m in [3, v], m == 3 (mod 4), surviving the sieve
// (odd numbers only, so prime 2 is excluded from the start).
// When sieving an odd prime p, for every v >= p^2 the removed composites are
// p*q with q in [p, v/p] surviving primes < p.  Multiplication by p permutes
// the two odd residue classes: p == 1 (mod 4) keeps classes,
// p == 3 (mod 4) swaps 1 <-> 3.
// After all odd primes p <= sqrt(n) are processed, c1[n] is exactly the number
// of primes p <= n with p == 1 (mod 4).

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    if (n < 5) { cout << 0 << "\n"; return 0; }
    int rt = (int)sqrtl((long double)n);
    while ((long long)rt * rt > n) --rt;
    while ((long long)(rt + 1) * (rt + 1) <= n) ++rt;

    vector<long long> vals;
    vals.reserve(2 * rt + 10);
    for (long long l = 1; l <= n; ) {
        long long v = n / l;
        long long r = n / v;
        vals.push_back(v);
        l = r + 1;
    }
    int m = (int)vals.size();
    vector<int> smallId(rt + 2, -1), largeId(rt + 2, -1);
    for (int i = 0; i < m; ++i) {
        long long v = vals[i];
        if (v <= rt) smallId[(int)v] = i;
        else largeId[(int)(n / v)] = i;
    }
    auto getId = [&](long long x) -> int {
        if (x <= rt) return smallId[(int)x];
        return largeId[(int)(n / x)];
    };

    vector<long long> c1(m, 0), c3(m, 0);
    for (int i = 0; i < m; ++i) {
        long long v = vals[i];
        if (v >= 5) c1[i] = (v - 5) / 4 + 1;
        if (v >= 3) c3[i] = (v - 3) / 4 + 1;
    }

    // ordinary sieve for odd primes <= rt
    vector<bool> composite(rt + 2, false);
    vector<int> primes;
    for (int p = 3; p <= rt; p += 2) {
        if (!composite[p]) {
            primes.push_back(p);
            if ((long long)p * p <= rt) {
                for (long long q = (long long)p * p; q <= rt; q += 2LL * p) composite[(int)q] = true;
            }
        }
    }

    for (int p : primes) {
        long long pp = (long long)p * p;
        if (pp > n) break;
        int idxPm1 = getId(p - 1);
        long long base1 = c1[idxPm1], base3 = c3[idxPm1];
        bool same = (p % 4 == 1);
        for (int i = 0; i < m && vals[i] >= pp; ++i) {
            long long u = vals[i] / p;
            int j = getId(u);
            long long d1 = c1[j] - base1;
            long long d3 = c3[j] - base3;
            if (same) { c1[i] -= d1; c3[i] -= d3; }
            else { c1[i] -= d3; c3[i] -= d1; }
        }
    }

    cout << c1[getId(n)] << "\n";
    return 0;
}
