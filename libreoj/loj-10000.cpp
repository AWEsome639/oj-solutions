#include <cstdio>
#include <algorithm>
#include <vector>
#include <utility>

using namespace std;
typedef long long ll;

// 活动安排: 经典区间调度, 按结束时间升序贪心
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { puts("0"); return 0; }

    vector<pair<ll, ll>> a(n); // (结束时间, 开始时间)
    for (int i = 0; i < n; i++) {
        ll s, f;
        if (scanf("%lld %lld", &s, &f) != 2) return 0;
        a[i] = make_pair(f, s);
    }
    sort(a.begin(), a.end());

    const ll NEG = -(1LL << 62);
    ll lastEnd = NEG;
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        ll f = a[i].first, s = a[i].second;
        // 相容条件: s >= lastEnd (区间左闭右开)
        if (s >= lastEnd) {
            ++cnt;
            lastEnd = f;
        }
    }
    printf("%d\n", cnt);
    return 0;
}
