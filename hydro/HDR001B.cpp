#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 100000 + 5;
static const int LOG = 18;
static const int CAP = 1001;
static int stG[LOG][MAXN], stL[LOG][MAXN], lg2_[MAXN];

static inline int lcmCap(int x, int y) {
    if (x >= CAP || y >= CAP) return CAP;
    int g = std::__gcd(x, y);
    long long v = 1LL * (x / g) * y;
    return v >= CAP ? CAP : (int)v;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%d", &stG[0][i]);
    for (int i = 0; i < n; i++) scanf("%d", &stL[0][i]);
    lg2_[1] = 0;
    for (int i = 2; i <= n; i++) lg2_[i] = lg2_[i >> 1] + 1;
    for (int k = 1; (1 << k) <= n; k++) {
        int len = 1 << k, half = len >> 1;
        for (int i = 0; i + len <= n; i++) {
            stG[k][i] = std::__gcd(stG[k - 1][i], stG[k - 1][i + half]);
            stL[k][i] = lcmCap(stL[k - 1][i], stL[k - 1][i + half]);
        }
    }
    auto rgcd = [&](int l, int r) -> int {
        int len = r - l + 1; int k = lg2_[len]; int p = 1 << k;
        return std::__gcd(stG[k][l], stG[k][r - p + 1]);
    };
    auto rlcm = [&](int l, int r) -> int {
        int len = r - l + 1; int k = lg2_[len]; int p = 1 << k;
        return lcmCap(stL[k][l], stL[k][r - p + 1]);
    };
    ll total = 0;
    int bestLen = 0;
    for (int l = 0; l < n; l++) {
        int lo = l, hi = n - 1, first = n;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (rgcd(l, mid) <= rlcm(l, mid)) { first = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        if (first == n) continue;
        if (rgcd(l, first) != rlcm(l, first)) continue;
        lo = first; hi = n - 1; int last = first;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (rgcd(l, mid) >= rlcm(l, mid)) { last = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        total += (last - first + 1);
        if (last - l + 1 > bestLen) bestLen = last - l + 1;
    }
    printf("%d %d\n", bestLen, (int)(total % MOD));
    return 0;
}
