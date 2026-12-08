#include <cstdio>
#include <queue>
#include <vector>

using namespace std;
typedef long long ll;

// 数列极差: 每次取两数 a,b 合并为 a*b+1.
// 最大 => 每步合并当前最小的两个数; 最小 => 每步合并当前最大的两个数.
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a;
    a.reserve(n > 0 ? n : 0);
    for (int i = 0; i < n; i++) {
        ll x;
        if (scanf("%lld", &x) != 1) return 0;
        a.push_back(x);
    }
    if (n < 2) { puts("0"); return 0; }

    // 最大值: 小根堆, 每次取最小的两个
    priority_queue<ll, vector<ll>, greater<ll>> small(a.begin(), a.end());
    while (small.size() > 1) {
        ll x = small.top(); small.pop();
        ll y = small.top(); small.pop();
        small.push(x * y + 1);
    }
    ll mx = small.top();

    // 最小值: 大根堆, 每次取最大的两个
    priority_queue<ll> big(a.begin(), a.end());
    while (big.size() > 1) {
        ll x = big.top(); big.pop();
        ll y = big.top(); big.pop();
        big.push(x * y + 1);
    }
    ll mn = big.top();

    printf("%lld\n", mx - mn);
    return 0;
}
