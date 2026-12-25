#include <bits/stdc++.h>
using namespace std;

// LOJ 6028 / "from CommonAnts" Prime Counting II
// Given n (<= 3e10) and m (2 <= m <= 12), output for each residue r = 0..m-1
// the number of primes p with 2 <= p <= n and p mod m == r.
//
// Combinatorial prime-counting sieve on all distinct values v = floor(n / i),
// extended to residue classes modulo m.
//
// Only residues coprime to m ("units") are maintained.  A prime not dividing m
// is a unit; multiplication by such a prime permutes the unit residue classes.
// Numbers whose residue is not a unit are divisible by some prime factor of m,
// so they can never be prime unless the number itself is one of those prime
// divisors of m.  Those few primes (2, 3, 5, 7, 11 as applicable) are handled
// separately at the end.
//
// c[v][t] = number of integers x in [2, v] with x mod m == unit[t] that have
// not been divided out by primes < current p (and are not divisible by primes
// dividing m, automatically since their residues are units).
// For prime p (not dividing m), the removed composites at v are p*q with
// q in [p, floor(v/p)] surviving before p:
//   d[t] = c[floor(v/p)][t] - c[p-1][t].
// They are subtracted from class (p * unit[t]) mod m.

int main() {
    long long n;
    int m;
    if (!(cin >> n >> m)) return 0;
    if (m == 1) { cout << 0 << "\n"; return 0; } // not in constraints (m > 1)

    // units: residues in [1, m-1] coprime to m
    vector<int> unit, unitId(m, -1);
    for (int r = 1; r < m; ++r) {
        int a = r, b = m;
        while (b) { int t = a % b; a = b; b = t; }
        if (a == 1) { unitId[r] = (int)unit.size(); unit.push_back(r); }
    }
    int U = (int)unit.size();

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
    int V = (int)vals.size();
    vector<int> smallId(rt + 2, -1), largeId(rt + 2, -1);
    for (int i = 0; i < V; ++i) {
        long long v = vals[i];
        if (v <= rt) smallId[(int)v] = i;
        else largeId[(int)(n / v)] = i;
    }
    auto getId = [&](long long x) -> int {
        if (x <= rt) return smallId[(int)x];
        return largeId[(int)(n / x)];
    };

    // c is val-major: each value has U consecutive counters
    vector<long long> c((size_t)V * U, 0);
    for (int i = 0; i < V; ++i) {
        long long v = vals[i];
        long long *row = &c[(size_t)i * U];
        for (int t = 0; t < U; ++t) {
            int r = unit[t];
            // integers x in [2, v] with x mod m == r: r, r+m, r+2m, ... <= v
            // r itself might be 1 (exclude x=1), else r >= 2 is the first.
            if (v < r) continue;
            long long cnt = (v - r) / m + 1; // count including r (>=1)
            if (r == 1) {
                // x = 1 is the first term and must be excluded (x starts from 2);
                // the next one is 1 + m.
                if (v >= (long long)1 + m) cnt = (v - (1 + m)) / m + 1;
                else cnt = 0;
            }
            row[t] = cnt;
        }
    }

    // ordinary sieve up to rt
    vector<bool> composite(rt + 2, false);
    vector<int> primes;
    for (int i = 2; i <= rt; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            if ((long long)i * i <= rt) {
                for (long long j = (long long)i * i; j <= rt; j += i) composite[(int)j] = true;
            }
        }
    }

    // permutation of unit classes induced by multiplying by p mod m
    vector<int> permT(U);
    long long *baseBuf = new long long[U];
    long long *dBuf = new long long[U];
    for (int p : primes) {
        if (m % p == 0) continue;
        long long pp = (long long)p * p;
        if (pp > n) break;
        int pr = p % m;
        for (int t = 0; t < U; ++t) permT[t] = unitId[(pr * unit[t]) % m];
        int idxPm1 = getId(p - 1);
        const long long *bp = &c[(size_t)idxPm1 * U];
        for (int t = 0; t < U; ++t) baseBuf[t] = bp[t];
        for (int i = 0; i < V && vals[i] >= pp; ++i) {
            int j = getId(vals[i] / p);
            const long long *cj = &c[(size_t)j * U];
            long long *ci = &c[(size_t)i * U];
            for (int t = 0; t < U; ++t) dBuf[t] = cj[t] - baseBuf[t];
            for (int t = 0; t < U; ++t) ci[permT[t]] -= dBuf[t];
        }
    }
    delete[] baseBuf;
    delete[] dBuf;

    vector<long long> ans(m, 0);
    const long long *rowN = &c[(size_t)getId(n) * U];
    for (int t = 0; t < U; ++t) ans[unit[t]] = rowN[t];

    // primes dividing m: only distinct prime divisors; m <= 12 so trial division is fine
    int tmp = m;
    for (int p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            if (p <= n) ans[p % m] += 1;
            while (tmp % p == 0) tmp /= p;
        }
    }
    if (tmp > 1 && tmp <= n) ans[tmp % m] += 1;

    for (int r = 0; r < m; ++r) cout << ans[r] << "\n";
    return 0;
}
