#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 1000000;
static int A1[MAXN], B1[MAXN], C1[MAXN];
static int A3[MAXN], B3[MAXN], C3[MAXN];
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    vector<char> isp(MAXN + 1, 1);
    isp[0] = isp[1] = 0;
    for (int i = 2; (long long)i * i <= MAXN; ++i)
        if (isp[i]) for (long long j = 1LL * i * i; j <= MAXN; j += i) isp[(int)j] = 0;
    vector<int> small;
    for (int p = 2; p <= 1000; ++p) if (isp[p]) small.push_back(p);
    int SZ = (int)small.size();
    // Variants 1 and 2: N = a + b^2 + c^2 or N = b + a^2 + c^2 with a<=b<=c and c<=1000
    for (int ia = 0; ia < SZ; ++ia) {
        int a = small[ia];
        for (int ib = ia; ib < SZ; ++ib) {
            int b = small[ib];
            long long bb = 1LL * b * b, aa = 1LL * a * a;
            for (int ic = ib; ic < SZ; ++ic) {
                int c = small[ic];
                long long cc = 1LL * c * c;
                long long n1 = a + bb + cc;
                long long n2 = b + aa + cc;
                if (n1 >= MAXN && n2 >= MAXN) break;
                if (n1 < MAXN && A1[n1] == 0) { A1[n1] = a; B1[n1] = b; C1[n1] = c; }
                if (n2 < MAXN && A1[n2] == 0) { A1[n2] = a; B1[n2] = b; C1[n2] = c; }
            }
        }
    }
    // Variant 3: N = c + a^2 + b^2, a<=b<=c, c prime can exceed 1000
    int W = (MAXN + 63) / 64;
    vector<uint64_t> P(W, 0), covered(W, 0);
    for (int x = 2; x < MAXN; ++x) if (isp[x]) P[x >> 6] |= 1ULL << (x & 63);
    uint64_t lastMask = ((MAXN & 63) == 0) ? ~0ULL : ((1ULL << (MAXN & 63)) - 1);
    for (int ia = 0; ia < SZ; ++ia) {
        int a = small[ia];
        long long aa = 1LL * a * a;
        for (int ib = ia; ib < SZ; ++ib) {
            int b = small[ib];
            long long s = aa + 1LL * b * b;
            long long minN = s + b;
            if (minN >= MAXN) break;
            int startPos = (int)minN;
            int j0 = startPos >> 6;
            int firstBit = startPos & 63;
            for (int j = j0; j < W; ++j) {
                long long base = 1LL * j * 64 - s;
                uint64_t cand;
                if (base < 0) {
                    if (base < -63) continue;
                    int d = (int)(-base);
                    cand = P[0] << d;
                } else {
                    int sw = (int)(base >> 6), off = (int)(base & 63);
                    cand = P[sw] >> off;
                    if (off && sw + 1 < W) cand |= P[sw + 1] << (64 - off);
                }
                if (j == j0 && firstBit) cand &= (~0ULL << firstBit);
                if (j == W - 1) cand &= lastMask;
                uint64_t fresh = cand & ~covered[j];
                if (fresh) {
                    covered[j] |= fresh;
                    uint64_t x = fresh;
                    while (x) {
                        int bit = __builtin_ctzll(x);
                        int N = (j << 6) + bit;
                        A3[N] = a; B3[N] = b; C3[N] = (int)(N - s);
                        x &= x - 1;
                    }
                }
            }
        }
    }
    int T = readInt();
    string out;
    out.reserve((size_t)T * 12);
    char buf[64];
    for (int tc = 1; tc <= T; ++tc) {
        int N = readInt();
        int a = 0, b = 0, c = 0;
        bool have1 = (N >= 0 && N < MAXN && A1[N] != 0);
        bool have3 = (N >= 0 && N < MAXN && A3[N] != 0);
        if (have1 && have3) {
            if (A1[N] < A3[N] || (A1[N] == A3[N] && (B1[N] < B3[N] || (B1[N] == B3[N] && C1[N] <= C3[N])))) {
                a = A1[N]; b = B1[N]; c = C1[N];
            } else { a = A3[N]; b = B3[N]; c = C3[N]; }
        } else if (have1) { a = A1[N]; b = B1[N]; c = C1[N]; }
        else if (have3) { a = A3[N]; b = B3[N]; c = C3[N]; }
        int len = snprintf(buf, sizeof(buf), "Case %d: %d %d %d\n", tc, a, b, c);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
