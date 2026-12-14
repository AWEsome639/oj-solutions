#include <bits/stdc++.h>
using namespace std;

const int MOD = 59393;

int n, k;
vector<int> a;

int eval(int x) {
    long long res = 0, pw = 1;
    for (int i = 0; i <= k; i++) {
        res = (res + (long long)a[i] * pw) % MOD;
        pw = pw * x % MOD;
    }
    return (int)res;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> k;
    a.resize(k + 1);
    for (int i = 0; i <= k; i++) cin >> a[i];
    if (n == 1) {
        cout << "0 " << eval(0) << "\n";
        return 0;
    }
    int extra = n - 2;
    int base = eval(1);
    vector<int> h(extra + 1);
    for (int x = 0; x <= extra; x++) h[x] = (eval(1 + x) - base + MOD) % MOD;
    vector<int> dp(extra + 1, -1), par(extra + 1, 0);
    dp[0] = 0;
    for (int s = 1; s <= extra; s++) {
        for (int x = 1; x <= s; x++) {
            if (dp[s - x] < 0) continue;
            int val = dp[s - x] + h[x];
            if (dp[s] < 0 || val > dp[s]) { dp[s] = val; par[s] = x; }
        }
    }
    vector<int> deg(n + 1, 1);
    int s = extra;
    int v = 1;
    while (s > 0) {
        int x = par[s];
        deg[v] += x;
        s -= x;
        v++;
    }
    int S = ((long long)n * base + dp[extra]) % MOD;
    // Pruefer decode from degrees
    vector<int> code;
    for (int i = 1; i <= n; i++)
        for (int t = 0; t < deg[i] - 1; t++) code.push_back(i);
    vector<int> codeCnt(n + 1, 0);
    for (int u : code) codeCnt[u]++;
    priority_queue<int, vector<int>, greater<int>> leaves;
    for (int i = 1; i <= n; i++) if (codeCnt[i] == 0) leaves.push(i);
    vector<pair<int,int>> edges;
    for (int u : code) {
        int leaf = leaves.top(); leaves.pop();
        edges.push_back({leaf, u});
        if (--codeCnt[u] == 0) leaves.push(u);
    }
    int l1 = leaves.top(); leaves.pop();
    int l2 = leaves.top(); leaves.pop();
    edges.push_back({l1, l2});
    cout << edges.size() << " " << S << "\n";
    for (auto e : edges) cout << e.first << " " << e.second << "\n";
    return 0;
}
// Time: O(n^2), Memory: O(n)
