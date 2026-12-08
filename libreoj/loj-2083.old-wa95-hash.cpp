// NOI2016 优秀的拆分: for each half-length L, block boundaries give LCP/LCS -> ranges of square starts
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <chrono>
#include <algorithm>
using namespace std;
typedef unsigned long long ull;
const int MAXN = 30005;
static char s[MAXN], rs[MAXN];
static ull h[MAXN], hr[MAXN], pw[MAXN];
static ull BASE;
static int n1;

static inline ull gh(ull *hsh, int l, int len) { return hsh[l + len] - hsh[l] * pw[len]; }

static int lcp(ull *hsh, int a, int b, int cap) {
    if (a >= n1 || b >= n1) return 0;
    int lo = 0, hi = min(min(n1 - a, n1 - b), cap);
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (gh(hsh, a, mid) == gh(hsh, b, mid)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

int main() {
    BASE = 1000003ULL ^ (ull)chrono::steady_clock::now().time_since_epoch().count();
    BASE |= 1ULL;
    while (BASE % 2 == 0) BASE++;
    pw[0] = 1;
    for (int i = 1; i < MAXN; i++) pw[i] = pw[i - 1] * BASE;
    static int f[MAXN], g[MAXN];
    long long ansAll = 0;
    int Tc;
    if (scanf("%d", &Tc) != 1) return 0;
    while (Tc--) {
        scanf("%s", s);
        n1 = strlen(s);
        for (int i = 0; i < n1; i++) rs[i] = s[n1 - 1 - i];
        h[0] = 0;
        for (int i = 0; i < n1; i++) h[i + 1] = h[i] * BASE + (ull)(s[i] - 'a' + 1);
        hr[0] = 0;
        for (int i = 0; i < n1; i++) hr[i + 1] = hr[i] * BASE + (ull)(rs[i] - 'a' + 1);
        for (int i = 0; i <= n1 + 1; i++) f[i] = g[i] = 0;
        static int df[MAXN], dg[MAXN];
        for (int i = 0; i <= n1 + 1; i++) df[i] = dg[i] = 0;
        for (int L = 1; 2 * L <= n1; L++) {
            for (int x = 0; x + L < n1; x += L) {
                int y = x + L;
                int c1 = lcp(h, x, y, L);
                int c2 = (x == 0) ? 0 : lcp(hr, n1 - x, n1 - y, L);
                int lo = max(x - L + 1, x - c2);
                int hi = min(x, x + c1 - L);
                if (lo > hi) continue;
                df[lo + 2 * L - 1]++; df[hi + 2 * L]--;
                dg[lo]++; dg[hi + 1]--;
            }
        }
        int cur = 0;
        for (int i = 0; i < n1; i++) { cur += df[i]; f[i] = cur; }
        cur = 0;
        for (int i = 0; i < n1; i++) { cur += dg[i]; g[i] = cur; }
        long long ans = 0;
        for (int i = 0; i + 1 < n1; i++) ans += 1LL * f[i] * g[i + 1];
        printf("%lld\n", ans);
    }
    return 0;
}
