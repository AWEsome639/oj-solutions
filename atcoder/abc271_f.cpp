#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N;
vector<vector<ll>> a;
map<ll, ll> cnt2[21][21];
ll ans = 0;
void dfs2(int i, int j, ll x) {
    x ^= a[i][j];
    if (i + j == N - 1) { cnt2[i][j][x]++; return; }
    if (i - 1 >= 0) dfs2(i - 1, j, x);
    if (j - 1 >= 0) dfs2(i, j - 1, x);
}
void dfs1(int i, int j, ll x) {
    x ^= a[i][j];
    if (i + j == N - 1) {
        ll want = x ^ a[i][j];
        auto it = cnt2[i][j].find(want);
        if (it != cnt2[i][j].end()) ans += it->second;
        return;
    }
    if (i + 1 < N) dfs1(i + 1, j, x);
    if (j + 1 < N) dfs1(i, j + 1, x);
}
int main(){
    scanf("%d", &N);
    a.assign(N, vector<ll>(N));
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) scanf("%lld", &a[i][j]);
    dfs2(N - 1, N - 1, 0);
    dfs1(0, 0, 0);
    printf("%lld\n", ans);
    return 0;
}
