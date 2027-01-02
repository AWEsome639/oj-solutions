#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
ll pw2mod(ll e, ll m) {
    if (m == 1) return 0;
    ll r = 1 % m, b = 2 % m;
    while (e > 0) {
        if (e & 1) r = (ll)((lll)r * b % m);
        b = (ll)((lll)b * b % m);
        e >>= 1;
    }
    return r;
}
int main(){
    int N;
    ll K;
    scanf("%d %lld", &N, &K);
    vector<int> P(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &P[i]);
    vector<int> ans(N + 1);
    vector<char> vis(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        if (vis[i]) continue;
        vector<int> cyc;
        int u = i;
        while (!vis[u]) { vis[u] = 1; cyc.push_back(u); u = P[u]; }
        int L = (int)cyc.size();
        ll e = pw2mod(K, L);
        for (int j = 0; j < L; j++) ans[cyc[j]] = cyc[(j + e) % L];
    }
    for (int i = 1; i <= N; i++) printf("%d%c", ans[i], i == N ? '\n' : ' ');
    return 0;
}
