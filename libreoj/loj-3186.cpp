#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
vector<ll> res;
void dfs(ll rem, ll minf, ll sum) {
    if (rem >= minf) res.push_back(sum + rem - 1);
    for (ll d = minf; d * d <= rem; ++d)
        if (rem % d == 0) dfs(rem / d, d, sum + d - 1);
}
int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    if (n == 1) { puts("1"); puts("0"); return 0; }
    dfs(n, 2, 0);
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    printf("%d\n", (int)res.size());
    for (size_t i = 0; i < res.size(); ++i) printf(i ? " %lld" : "%lld", res[i]);
    putchar('\n');
    return 0;
}
