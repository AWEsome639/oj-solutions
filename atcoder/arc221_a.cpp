#include <cstdio>
#include <vector>
#include <utility>
const long long MOD = 998244353LL;
long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }
long long extgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
long long modinv(long long a, long long m) {
    long long x, y;
    extgcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}
long long getMod(long long a, long long m) { a %= m; if (a < 0) a += m; return a; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    long long inv2 = (MOD + 1) / 2;
    while (T--) {
        long long N, A, B, C, D;
        scanf("%lld %lld %lld %lld %lld", &N, &A, &B, &C, &D);
        long long g = A * D - B * C;
        if (g < 0) g = -g;
        long long ans = 0;
        if (g == 0) {
            long long h = gcdll(A, C);
            long long Ap = A / h;
            long long Bp = B / Ap;
            long long nm = N % MOD, np1 = (N + 1) % MOD;
            ans = (h % MOD) * nm % MOD * np1 % MOD * inv2 % MOD;
            ans = (ans + (nm * getMod(Bp, MOD))) % MOD;
        } else {
            std::vector<std::pair<long long, int> > fac;
            long long x = g;
            for (long long p = 2; p * p <= x; p++) {
                if (x % p == 0) {
                    int e = 0;
                    while (x % p == 0) { x /= p; e++; }
                    fac.push_back(std::make_pair(p, e));
                }
            }
            if (x > 1) fac.push_back(std::make_pair(x, 1));
            std::vector<std::pair<long long, long long> > dv;
            dv.push_back(std::make_pair(1LL, 1LL));
            for (size_t fi = 0; fi < fac.size(); fi++) {
                long long p = fac[fi].first;
                int e = fac[fi].second;
                std::vector<std::pair<long long, long long> > nd;
                long long pe = 1, ph = 1;
                for (int k = 0; k <= e; k++) {
                    if (k == 1) { pe = p; ph = p - 1; }
                    else if (k >= 2) { pe *= p; ph *= p; }
                    for (size_t j = 0; j < dv.size(); j++)
                        nd.push_back(std::make_pair(dv[j].first * pe, dv[j].second * ph));
                }
                dv.swap(nd);
            }
            for (size_t di = 0; di < dv.size(); di++) {
                long long d = dv[di].first, phi = dv[di].second;
                // A i + B = 0 mod d
                long long g1 = gcdll(A % d, d);
                long long m1, r1;
                long long cnt1 = 0;
                bool ok1 = (B % g1 == 0);
                if (ok1) {
                    m1 = d / g1;
                    if (m1 == 1) r1 = 0;
                    else {
                        long long a2 = getMod(A / g1, m1);
                        long long inv = modinv(a2, m1);
                        r1 = getMod(-(B / g1), m1) * inv % m1;
                    }
                }
                long long g2 = gcdll(C % d, d);
                bool ok2 = (D % g2 == 0);
                long long m2, r2;
                if (ok2) {
                    m2 = d / g2;
                    if (m2 == 1) r2 = 0;
                    else {
                        long long c2 = getMod(C / g2, m2);
                        long long inv = modinv(c2, m2);
                        r2 = getMod(-(D / g2), m2) * inv % m2;
                    }
                }
                if (ok1 && ok2) {
                    long long gg = gcdll(m1, m2);
                    long long diff = getMod(r2 - r1, gg);
                    long long cnt = 0;
                    if (diff == 0) {
                        long long L = m1 / gg * m2;
                        long long i0 = r1;
                        if (m2 / gg > 1) {
                            long long t = (getMod((r2 - r1) / gg, m2 / gg)) * modinv(getMod(m1 / gg, m2 / gg), m2 / gg) % (m2 / gg);
                            i0 = (r1 + (long long)((__int128)m1 * t % L)) % L;
                        }
                        if (i0 == 0) i0 = L;
                        if (i0 <= N) cnt = (N - i0) / L + 1;
                    }
                    ans = (ans + (phi % MOD) * (cnt % MOD)) % MOD;
                }
                (void)cnt1;
            }
        }
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
