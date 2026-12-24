#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static vector<ll> genSums(const vector<ll> &w, int l, int r) {
    vector<ll> sums(1, 0);
    for (int i = l; i < r; ++i) {
        int sz = (int)sums.size();
        sums.reserve(sz * 2);
        for (int j = 0; j < sz; ++j) sums.push_back(sums[j] + w[i]);
    }
    sort(sums.begin(), sums.end());
    return sums;
}
static bool canMake(const vector<ll> &L, const vector<ll> &R, ll target) {
    int i = 0, j = (int)R.size() - 1;
    while (i < (int)L.size() && j >= 0) {
        ll s = L[i] + R[j];
        if (s == target) return true;
        if (s < target) ++i;
        else --j;
    }
    return false;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int M, N;
        scanf("%d %d", &M, &N);
        vector<ll> cap(M);
        for (int j = 0; j < M; ++j) scanf("%lld", &cap[j]);
        vector<vector<char>> edge(M, vector<char>(N, 0));
        for (int i = 0; i < N; ++i) {
            int X;
            scanf("%d", &X);
            vector<ll> g(X);
            for (int j = 0; j < X; ++j) scanf("%lld", &g[j]);
            int mid = X / 2;
            vector<ll> L = genSums(g, 0, mid);
            vector<ll> R = genSums(g, mid, X);
            for (int j = 0; j < M; ++j) {
                if (canMake(L, R, cap[j])) edge[j][i] = 1;
            }
        }
        vector<int> order(M);
        for (int j = 0; j < M; ++j) order[j] = j;
        sort(order.begin(), order.end(), [&](int a, int b) { return cap[a] > cap[b]; });
        vector<int> matchVault(N, -1), seen(N, 0);
        int stamp = 0;
        function<bool(int)> dfs = [&](int eater) -> bool {
            for (int v = 0; v < N; ++v) {
                if (!edge[eater][v] || seen[v] == stamp) continue;
                seen[v] = stamp;
                if (matchVault[v] == -1 || dfs(matchVault[v])) {
                    matchVault[v] = eater;
                    return true;
                }
            }
            return false;
        };
        ll total = 0;
        for (int e : order) {
            ++stamp;
            if (dfs(e)) total += cap[e];
        }
        out += to_string(total);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
