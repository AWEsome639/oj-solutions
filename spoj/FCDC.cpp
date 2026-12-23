#include <bits/stdc++.h>
using namespace std;
static int countInFact(int n, int p) {
    int cnt = 0;
    while (n) { n /= p; cnt += n; }
    return cnt;
}
static int minIForPrimePower(int p, int e) {
    int lo = 1, hi = p * e;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (countInFact(mid, p) >= e) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
static int factorialThreshold(int x) {
    if (x == 1) return 1;
    int best = 1;
    int n = x;
    for (int p = 2; 1LL * p * p <= n; ++p) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; ++e; }
            best = max(best, minIForPrimePower(p, e));
        }
    }
    if (n > 1) best = max(best, n);
    return best;
}
int main() {
    int a, b;
    if (scanf("%d %d", &a, &b) != 2) return 0;
    int fa = factorialThreshold(a);
    int fb = factorialThreshold(b);
    int ans = fb > fa ? fb - fa : 0;
    printf("%d\n", ans);
    return 0;
}
