#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static const int MAXN = 1000000;
static int phi[MAXN + 1];
static ll fval[MAXN + 1];
static char ibuf[1 << 20];
static size_t ipos = 0, isize = 0;
static inline char rc() {
    if (ipos >= isize) { isize = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (isize == 0) return 0; }
    return ibuf[ipos++];
}
static inline int nextInt() {
    char c = rc();
    while (c && (c < '0' || c > '9')) c = rc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = rc(); }
    return x;
}
static inline void append128(string &out, i128 x) {
    if (x == 0) { out.push_back('0'); return; }
    char buf[50]; int n = 0;
    while (x > 0) { buf[n++] = char('0' + (int)(x % 10)); x /= 10; }
    while (n) out.push_back(buf[--n]);
}
int main() {
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int p = 2; p <= MAXN; ++p) {
        if (phi[p] == p) {
            for (int j = p; j <= MAXN; j += p) phi[j] -= phi[j] / p;
        }
    }
    for (int d = 1; d <= MAXN; ++d) {
        ll val = (ll)d * phi[d];
        for (int m = d; m <= MAXN; m += d) fval[m] += val;
    }
    string out;
    out.reserve(1 << 22);
    int T = nextInt();
    for (int tc = 0; tc < T; ++tc) {
        int n = nextInt();
        i128 val = (i128)n * ((i128)fval[n] + 1) / 2;
        append128(out, val);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
