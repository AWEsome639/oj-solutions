#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

vector<ull> fib;
map<pair<ull, int>, ll> memo;

ll solve(ull n, int i) {
    if (n == 1) return 1;
    pair<ull, int> key = make_pair(n, i);
    map<pair<ull, int>, ll>::iterator it = memo.find(key);
    if (it != memo.end()) return it->second;
    ll res = 0;
    for (int j = i; j < (int)fib.size() && fib[j] <= n; j++) {
        if (n % fib[j] == 0) res += solve(n / fib[j], j);
    }
    memo[key] = res;
    return res;
}

int main() {
    ull a = 1, b = 1;
    while (true) {
        ull c = a + b;
        if (c > (ull)1e18) break;
        fib.push_back(c);
        a = b;
        b = c;
    }
    int t;
    scanf("%d", &t);
    while (t--) {
        ull n;
        scanf("%llu", &n);
        printf("%lld\n", solve(n, 0));
    }
    return 0;
}
// Time: O(t * d * F), Memory: O(d * F)
