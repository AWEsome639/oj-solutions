#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

static char inbuf[1 << 20];
static size_t inlen = 0, inpos = 0;
static inline int gc() {
    if (inpos >= inlen) {
        inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen == 0) return -1;
    }
    return inbuf[inpos++];
}
static inline ll readInt() {
    int c;
    do { c = gc(); } while (c <= ' ' && c != -1);
    if (c == -1) return -1;
    ll x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    ll nn = readInt();
    if (nn <= 0) return 0;
    ll qq = readInt();
    if (qq < 0) return 0;
    int n = (int)nn, q = (int)qq;
    vector<ll> A(n), B(n);
    for (int i = 0; i < n; i++) A[i] = readInt();
    for (int i = 0; i < n; i++) B[i] = readInt();
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    // M = 2^43: 1/M ~ 1.14e-13 < 1e-12 <= gap between distinct fractions.
    const int SHIFT = 43;
    const i128 M = ((i128)1 << SHIFT);
    vector<i128> AM(n);
    for (int i = 0; i < n; i++) AM[i] = (i128)A[i] * M;
    const i128 XMAX = (i128)A[n - 1] * M;
    const i128 MARGIN = ((i128)1 << SHIFT) / 100000; // 1e-5 * M

    string out;
    out.reserve((size_t)q * 16);
    while (q--) {
        ll c = readInt();

        // Phase 1: double binary search for a rough location of the c-th value.
        double lo = 0.0, hi = (double)A[n - 1] / (double)B[0] + 1.0;
        for (int it = 0; it < 75; it++) {
            double mid = (lo + hi) * 0.5;
            int p = 0;
            ll cnt = 0;
            for (int i = 0; i < n; i++) {
                while (p < n && (double)B[p] * mid < (double)A[i]) p++;
                cnt += n - p;
            }
            if (cnt >= c) hi = mid; else lo = mid;
        }
        double r = hi;

        // Phase 2: exact integer binary search on X/M inside a verified bracket.
        i128 xlo = 0, xhi = XMAX;
        i128 approx = (i128)((long double)r * (long double)M);
        i128 l = approx - MARGIN, h = approx + MARGIN;
        if (l < 0) l = 0;
        if (h > XMAX) h = XMAX;
        int p = 0; ll cl = 0, ch = 0;
        for (int i = 0; i < n; i++) {
            while (p < n && l * (i128)B[p] < AM[i]) p++;
            cl += n - p;
        }
        p = 0;
        for (int i = 0; i < n; i++) {
            while (p < n && h * (i128)B[p] < AM[i]) p++;
            ch += n - p;
        }
        if (cl < c && ch >= c) { xlo = l; xhi = h; }
        while (xhi - xlo > 1) {
            i128 mid = (xlo + xhi) >> 1;
            p = 0;
            ll cnt = 0;
            for (int i = 0; i < n; i++) {
                while (p < n && mid * (i128)B[p] < AM[i]) p++;
                cnt += n - p;
            }
            if (cnt >= c) xhi = mid; else xlo = mid;
        }

        // The c-th value lies in ((xhi-1)/M, xhi/M], containing exactly one
        // distinct fraction value.  For each row, test its largest fraction <= xhi/M.
        p = 0;
        ll ansA = -1, ansB = -1;
        for (int i = 0; i < n; i++) {
            while (p < n && xhi * (i128)B[p] < AM[i]) p++;
            if (p < n && (xhi - 1) * (i128)B[p] < AM[i]) {
                ansA = A[i];
                ansB = B[p];
                break;
            }
        }
        ll g = gcdll(ansA, ansB);
        out += to_string(ansA / g);
        out += ' ';
        out += to_string(ansB / g);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
