// LOJ 2073 「JSOI2016」扭动的回文串
// Manacher 求 A 中每个中心的最长回文 [l,r]，再哈希 + 二分求 A 向左 / B 向右的最长匹配 b，
// 答案 = max(普通回文, (r-l+1) + 2b)。对 (A,B) 和对 (rev B, rev A) 各做一遍覆盖两类中心。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
static const int N = 100005;
static const ll MOD1 = 1000000007LL, MOD2 = 1000000009LL, BASE = 131;

int n;
char A[N], B[N];
int d1[N], d2[N];
ll pw1[N], pw2[N];
ll ha1[N], ha2[N], hb1[N], hb2[N], hr1[N], hr2[N];

void manacher(const char *s, int *o1, int *o2) {
    // o1: 奇回文半径(含中心), o2: 偶回文半径(中心在 i-1,i 之间)
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : min(o1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        o1[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : min(o2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        o2[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
}

void buildHash(const char *s, ll *h1, ll *h2, int len) {
    h1[0] = h2[0] = 0;
    for (int i = 1; i <= len; i++) {
        h1[i] = (h1[i - 1] * BASE + (s[i - 1] - 'A' + 1)) % MOD1;
        h2[i] = (h2[i - 1] * BASE + (s[i - 1] - 'A' + 1)) % MOD2;
    }
}

static inline bool eqSeg(ll *g1, ll *g2, ll *h1, ll *h2, int l, int p, int len) {
    // 串1 [l,l+len) vs 串2 [p,p+len)
    ll a1 = (g1[l + len] - g1[l] * pw1[len]) % MOD1; if (a1 < 0) a1 += MOD1;
    ll b1 = (h1[p + len] - h1[p] * pw1[len]) % MOD1; if (b1 < 0) b1 += MOD1;
    if (a1 != b1) return false;
    ll a2 = (g2[l + len] - g2[l] * pw2[len]) % MOD2; if (a2 < 0) a2 += MOD2;
    ll b2 = (h2[p + len] - h2[p] * pw2[len]) % MOD2; if (b2 < 0) b2 += MOD2;
    return a2 == b2;
}

int lcpExt(int raStart, int bStart) {
    // RA[raStart..] 与 B[bStart..] 的 LCP，RA = reverse(A)
    if (raStart < 0 || bStart < 0 || raStart > n || bStart > n) return 0;
    int hi = min(n - raStart, n - bStart);
    int lo = 0;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (eqSeg(hr1, hr2, hb1, hb2, raStart, bStart, mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

int solve(const char *AA, const char *BB) {
    // 复制到全局 A/B
    memcpy(A, AA, n);
    memcpy(B, BB, n);
    manacher(A, d1, d2);
    d2[n] = 0;   // 边界：中心在最后一个字符之后的空回文
    buildHash(A, ha1, ha2, n);
    buildHash(B, hb1, hb2, n);
    // reverse(A)
    char RA[N];
    for (int i = 0; i < n; i++) RA[i] = A[n - 1 - i];
    buildHash(RA, hr1, hr2, n);
    (void)ha1; (void)ha2; (void)hb1; (void)hb2;

    int ans = 1;
    for (int i = 0; i <= n; i++) {
        // 奇回文中心 i
        if (i < n) {
            int l = i - d1[i] + 1, r = i + d1[i] - 1;
            int b = lcpExt(n - l, r);   // A[l-1],A[l-2]... vs B[r],B[r+1]...
            b = min(b, min(l, n - r));
            ans = max(ans, (r - l + 1) + 2 * b);
        }
        // 偶回文中心在 i-1 与 i 之间
        {
            int l = i - d2[i], r = i + d2[i] - 1;
            // 空回文时 l=i, r=i-1，比较 A[i-1] 与 B[i-1]
            int b = lcpExt(n - l, r);
            b = min(b, min(l, n - r));
            ans = max(ans, (r - l + 1) + 2 * b);
        }
    }
    return ans;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", A);
    scanf("%s", B);
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i <= n + 1; i++) {
        pw1[i] = pw1[i - 1] * BASE % MOD1;
        pw2[i] = pw2[i - 1] * BASE % MOD2;
    }
    char A0[N], B0[N];
    memcpy(A0, A, n); memcpy(B0, B, n);
    int ans1 = solve(A0, B0);
    char rb[N], ra[N];
    for (int i = 0; i < n; i++) { rb[i] = B0[n - 1 - i]; ra[i] = A0[n - 1 - i]; }
    int ans2 = solve(rb, ra);
    int ans = max(ans1, ans2);
    printf("%d\n", ans);
    return 0;
}
