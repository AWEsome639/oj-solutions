#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 300005;
const ll INF = 4e18;

struct Data {
    ll val, cnt;
    bool operator<(const Data &b) const {
        return val != b.val ? val < b.val : cnt < b.cnt;
    }
    Data operator+(const Data &b) const {
        return {val + b.val, cnt + b.cnt};
    }
    Data operator+(ll b) const {
        return {val + b, cnt};
    }
};

int n, k;
ll tot, mid;
vector<pair<int, ll>> adj[MAXN];
int par[MAXN];
vector<int> order;

Data dp[3][MAXN];

Data upd(Data b) { return {b.val - mid, b.cnt + 1}; }

void solveDP() {
    for (int i = 1; i <= n; i++) {
        dp[0][i] = {0, 0};
        dp[1][i] = {0, 0};
        dp[2][i] = {-mid, 1};
    }
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        for (auto e : adj[u]) {
            int v = e.first;
            ll w = e.second;
            if (v == par[u]) continue;
            Data d2 = max(dp[2][u] + dp[0][v], upd(dp[1][u] + dp[1][v] + w));
            Data d1 = max(dp[1][u] + dp[0][v], dp[0][u] + dp[1][v] + w);
            Data d0 = dp[0][u] + dp[0][v];
            dp[2][u] = d2;
            dp[1][u] = d1;
            dp[0][u] = d0;
        }
        dp[0][u] = max(dp[0][u], max(upd(dp[1][u]), dp[2][u]));
    }
}

int main() {
    if (scanf("%d%d", &n, &k) != 2) return 0;
    k += 1;  // cut K edges -> K+1 disjoint chains
    tot = 0;
    for (int i = 1; i < n; i++) {
        int x, y; ll v;
        scanf("%d%d%lld", &x, &y, &v);
        adj[x].push_back({y, v});
        adj[y].push_back({x, v});
        tot += v >= 0 ? v : -v;
    }
    par[1] = 0;
    vector<int> stk;
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (auto e : adj[u]) {
            int v = e.first;
            if (v != par[u]) { par[v] = u; stk.push_back(v); }
        }
    }

    ll l = -tot, r = tot, res = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        solveDP();
        if (dp[0][1].cnt >= k) { l = mid + 1; res = mid; }
        else r = mid - 1;
    }
    mid = res;
    solveDP();
    printf("%lld\n", res * k + dp[0][1].val);
    return 0;
}
