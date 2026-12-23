#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull kthLong(int j, ull r, ull k) {
    if (j == 0) return 0;
    ull rL = r / 2, rR = r - rL;
    if (k <= rL) return kthLong(j - 1, rL, k);
    return (1ULL << (j - 1)) + kthLong(j - 1, rR, k - rL);
}
static ull kthShort(int j, ull r, ull k) {
    if (j == 0) return 0;
    ull rL = r / 2, rR = r - rL;
    ull half = 1ULL << (j - 1);
    ull sL = half - rL, sR = half - rR;
    if (k <= sL) return kthShort(j - 1, rL, k);
    return half + kthShort(j - 1, rR, k - sL);
}
static string solve(ull n, ull k) {
    if (n == 1) return k == 1 ? "1" : "OOPS";
    if (n == 2) return k == 1 ? "1" : "OOPS";
    if (k == 1) return "1";
    if (k == 2) return to_string(n);
    k -= 2;
    ull d0 = n - 1;
    for (int j = 0; j < 62; ++j) {
        ull P = 1ULL << j;
        if (P > d0) break;
        ull q = d0 / P, r = d0 % P;
        bool shortValid = (q >= 4);
        bool longValid = (q + 1 >= 4);
        if (!shortValid && !longValid) break;
        ull cntLong = longValid ? r : 0;
        ull cntShort = shortValid ? (P - r) : 0;
        ull cnt = cntLong + cntShort;
        if (k > cnt) { k -= cnt; continue; }
        ull pos;
        if ((q & 1ULL) && cntLong > 0) {
            if (k <= cntLong) pos = kthLong(j, r, k);
            else pos = kthShort(j, r, k - cntLong);
        } else if (!(q & 1ULL)) {
            pos = k - 1;
        } else {
            pos = kthShort(j, r, k);
        }
        ull off = 0, len = d0, p = pos;
        for (int level = j; level >= 1; --level) {
            ull bit = 1ULL << (level - 1);
            ull left = len / 2;
            if (p < bit) { len = left; }
            else { off += left; p -= bit; len -= left; }
        }
        ull x = 1 + off + len / 2;
        return to_string(x);
    }
    return "OOPS";
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        ull n, k;
        scanf("%llu %llu", &n, &k);
        out += solve(n, k) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
