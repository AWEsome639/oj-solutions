#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

struct Val {
    int len;
    long long val;
};

int n, m;
vector<int> fa;
vector<Val> dp;
vector<long long> pw;

Val concat(const Val& A, const Val& B) {
    Val R;
    R.len = A.len + B.len;
    R.val = (A.val * pw[B.len] + B.val) % MOD;
    return R;
}

int find(int x) {
    if (fa[x] == x) return x;
    vector<int> path;
    int y = x;
    while (fa[y] != y) {
        path.push_back(y);
        y = fa[y];
    }
    int r = y;
    for (int i = (int)path.size() - 1; i >= 0; --i) {
        int node = path[i];
        int par = fa[node];
        dp[node] = concat(dp[node], dp[par]);
        fa[node] = r;
    }
    return r;
}

Val get(int x) {
    find(x);
    return dp[x];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;

    int maxNodes = 2 * n + 5;
    fa.resize(maxNodes);
    dp.resize(maxNodes);
    pw.resize(n + 2);
    pw[0] = 1;
    for (int i = 1; i <= n + 1; ++i) pw[i] = pw[i - 1] * 10 % MOD;

    for (int i = 0; i < maxNodes; ++i) {
        fa[i] = i;
        dp[i] = {0, 0};
    }

    int nextVtx = n;
    for (int e = 1; e <= m; ++e) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        int ru = find(u);
        int rv = find(v);
        if (ru == rv) continue;

        Val du = get(u);
        Val dv = get(v);
        Val edge = {1, e};

        dp[ru] = concat(concat(dp[ru], edge), dv);
        dp[rv] = concat(concat(dp[rv], edge), du);

        int w = nextVtx++;
        fa[ru] = w;
        fa[rv] = w;
        dp[w] = {0, 0};
    }

    for (int i = 0; i < n; ++i) {
        cout << get(i).val << "\n";
    }
    return 0;
}
// Time: O((N + M) alpha(N)), Memory: O(N)
