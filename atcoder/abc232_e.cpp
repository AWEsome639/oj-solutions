#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
static ll md(ll x){ x %= MOD; if (x < 0) x += MOD; return x; }
int main(){
    ll H, W, K; if (scanf("%lld %lld %lld", &H, &W, &K) != 3) return 0;
    ll x1, y1, x2, y2; if (scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2) != 4) return 0;
    // states: a = on target, b = same row as target (col != y2), c = same col, d = neither
    ll a = 0, b = 0, c = 0, d = 0;
    if (x1 == x2 && y1 == y2) a = 1;
    else if (x1 == x2) b = 1;
    else if (y1 == y2) c = 1;
    else d = 1;
    ll w1 = md(W - 1), w2 = md(W - 2), h1 = md(H - 1), h2 = md(H - 2), hw = md(H + W - 4);
    for (ll i = 0; i < K; i++){
        ll na = (b + c) % MOD;
        ll nb = (a * w1 + b * w2 + d) % MOD;
        ll nc = (a * h1 + c * h2 + d) % MOD;
        ll nd = (b * h1 + c * w1 + d * hw) % MOD;
        a = na; b = nb; c = nc; d = nd;
    }
    printf("%lld\n", a % MOD);
    return 0;
}
