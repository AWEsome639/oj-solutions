#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;
long long pw(long long b, long long e) {
    long long r = 1 % MOD; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> A(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &A[i]);
    vector<int> par(n + 1, 0), st;
    st.reserve(n);
    for (int i = 1; i <= n; i++) {
        int last = 0;
        while (!st.empty() && st.back() != A[i]) { last = st.back(); st.pop_back(); }
        par[i] = A[i];
        if (last) par[last] = i;
        st.push_back(i);
    }
    vector<vector<int>> ch(n + 1);
    vector<int> roots;
    for (int i = 1; i <= n; i++) {
        if (par[i]) ch[par[i]].push_back(i); else roots.push_back(i);
    }
    vector<int> order;
    order.reserve(n);
    for (size_t k = 0; k < roots.size(); k++) order.push_back(roots[k]);
    for (size_t head = 0; head < order.size(); head++) {
        int v = order[head];
        for (int c : ch[v]) order.push_back(c);
    }
    vector<long long> sz(n + 1, 1);
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int v = order[idx];
        long long s = 1;
        for (int c : ch[v]) s += sz[c];
        sz[v] = s;
    }
    long long fact = 1;
    for (int k = 2; k <= n; k++) fact = fact * k % MOD;
    long long ans = fact;
    for (int v = 1; v <= n; v++) ans = ans * pw(sz[v] % MOD, MOD - 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
