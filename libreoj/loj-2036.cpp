// LOJ #2036 「SHOI2015」自动刷题机：对 n 二分，切题数随 n 非增
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int l;
long long k;
vector<long long> a;

long long count_ac(long long n) {
    long long cur = 0, c = 0;
    for (int i = 0; i < l; i++) {
        long long x = a[i];
        if (x > 0) cur += x;
        else { cur += x; if (cur < 0) cur = 0; }
        if (cur >= n) { c++; cur = 0; }
    }
    return c;
}

int main() {
    if (scanf("%d %lld", &l, &k) != 2) return 0;
    a.resize(l);
    for (int i = 0; i < l; i++) scanf("%lld", &a[i]);
    if (k <= 0) { printf("-1\n"); return 0; }
    const long long HI = 1000000000000000000LL; // 1e18
    if (count_ac(1) < k) { printf("-1\n"); return 0; }
    // 最小 n 使 count_ac(n) <= k
    long long lo = 1, hi = HI, mn = HI;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_ac(mid) <= k) { mn = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    if (count_ac(mn) != k) { printf("-1\n"); return 0; }
    // 最大 n 使 count_ac(n) >= k
    lo = 1; hi = HI;
    long long mx = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_ac(mid) >= k) { mx = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld %lld\n", mn, mx);
    return 0;
}
