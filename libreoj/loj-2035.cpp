#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;
int n, m;
ll a[3005], s[3005], dp[2][3005];
// lines y = k*x + b, slopes strictly decreasing, queries increasing
struct Line { ll k, b; };
ll eval(const Line &l, ll x) { return l.k * x + l.b; }
int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) { scanf("%lld", &a[i]); s[i] = s[i-1] + a[i]; }
    ll tot = s[n];
    // dp[t][i]: partition first i segments into t days, min sum of squares
    for (int i = 1; i <= n; i++) dp[1][i] = s[i]*s[i];
    for (int t = 2; t <= m; t++) {
        int cur = t & 1, prv = cur ^ 1;
        for (int i = 0; i <= n; i++) dp[cur][i] = INF;
        vector<Line> q; q.reserve(n + 2);
        size_t head = 0;
        // add j = t-1 first
        auto add = [&](ll k, ll b) {
            Line nl{k, b};
            while (q.size() >= head + 2) {
                Line &l1 = q[q.size()-2], &l2 = q.back();
                // intersection(l1,l2) >= intersection(l2,nl) -> pop l2
                // (b2-b1)/(k1-k2) >= (b3-b2)/(k2-k3) with k1>k2>k3
                __int128 lhs = (__int128)(l2.b - l1.b) * (l2.k - nl.k);
                __int128 rhs = (__int128)(nl.b - l2.b) * (l1.k - l2.k);
                if (lhs >= rhs) q.pop_back(); else break;
            }
            q.push_back(nl);
        };
        auto get = [&](ll x) {
            while (head + 1 < q.size() && eval(q[head+1], x) <= eval(q[head], x)) head++;
            return eval(q[head], x);
        };
        if (dp[prv][t-1] < INF) add(-2*s[t-1], dp[prv][t-1] + s[t-1]*s[t-1]);
        for (int i = t; i <= n; i++) {
            dp[cur][i] = s[i]*s[i] + get(s[i]);
            if (dp[prv][i] < INF) add(-2*s[i], dp[prv][i] + s[i]*s[i]);
        }
    }
    ll best = dp[m & 1][n];
    printf("%lld\n", (ll)m * best - tot * tot);
    return 0;
}
