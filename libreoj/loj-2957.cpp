#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int N, C, D;
    ll A, B;
    if (scanf("%d %lld %lld %d %d", &N, &A, &B, &C, &D) != 5) return 0;
    vector<int> s(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &s[i]);
    int L = C + 1, R = N - D;
    if (L > R) { printf("%lld\n", B - A + 1); return 0; }
    // cycle length of each column under permutation s
    vector<int> clen(N + 1, 0);
    vector<char> vis(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        if (vis[i]) continue;
        int len = 0, cur = i;
        do { vis[cur] = 1; len++; cur = s[cur]; } while (cur != i);
        cur = i;
        do { clen[cur] = len; cur = s[cur]; } while (cur != i);
    }
    ll lo = A - 1, hi = B - 1;
    // period = lcm of cycle lengths of surviving columns, capped at hi+1
    ll period = 1;
    for (int j = L; j <= R; j++) {
        ll g = gcdll(period, (ll)clen[j]);
        __int128 v = (__int128)(period / g) * clen[j];
        if (v > hi) { period = hi + 1; break; }
        period = (ll)v;
    }
    if (period > hi) period = hi + 1; // only t = 0 may be divisible
    ll ans;
    if (lo == 0) ans = hi / period + 1; // t = 0 always counts
    else ans = hi / period - (lo - 1) / period;
    printf("%lld\n", ans);
    return 0;
}
