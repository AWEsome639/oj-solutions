#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int par[200005];
int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}
int main(){
    int N;
    scanf("%d", &N);
    vector<int> P(N), Q(N);
    for (int i = 0; i < N; i++) scanf("%d", &P[i]);
    for (int i = 0; i < N; i++) scanf("%d", &Q[i]);
    for (int i = 1; i <= N; i++) par[i] = i;
    for (int i = 0; i < N; i++) {
        int a = find(P[i]), b = find(Q[i]);
        if (a != b) par[a] = b;
    }
    vector<int> cnt(N + 1, 0);
    for (int i = 1; i <= N; i++) cnt[find(i)]++;
    vector<ll> L(N + 2, 0);
    if (N >= 1) L[1] = 1;
    if (N >= 2) L[2] = 3;
    for (int i = 3; i <= N; i++) L[i] = (L[i - 1] + L[i - 2]) % MOD;
    ll ans = 1;
    for (int i = 1; i <= N; i++) if (cnt[i] > 0) ans = ans * L[cnt[i]] % MOD;
    printf("%lld\n", ans);
    return 0;
}
