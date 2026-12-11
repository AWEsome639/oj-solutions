// LOJ 552 「LibreOJ Round #8」MIN&MAX I
// 期望三元环个数。推导：按位置跨度 m=k-i 分组，可得 s(m)=4/(m(m+1))，
// E(n) = sum_{m=2}^{n-1} (n-m)*s(m) = 2(n+1) - 4*H_n，答案对 998244353 取模。
#include <cstdio>
#include <algorithm>
typedef long long ll;
static const ll P = 998244353;

static ll pw(ll b, ll e) {
    ll r = 1; b %= P;
    while (e > 0) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; }
    return r;
}

static const int BS = 1 << 16;
static ll pre[BS + 1];

// sum_{i=a}^{b} 1/i  (mod P)，分块批量求逆
static ll sumInv(ll a, ll b) {
    ll s = 0;
    for (ll st = a; st <= b; st += BS) {
        ll ed = std::min(b, st + BS - 1);
        int len = (int)(ed - st + 1);
        pre[0] = 1;
        for (int t = 0; t < len; t++) pre[t + 1] = pre[t] * ((st + t) % P) % P;
        ll cur = pw(pre[len], P - 2);
        for (int t = len - 1; t >= 0; t--) {
            ll x = (st + t) % P;
            s = (s + cur * pre[t]) % P;
            cur = cur * x % P;
        }
    }
    return s;
}

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    ll H;
    if (n >= P - 1) H = 0;                                  // H_{P-1} = 0
    else if (n > (P - 1) / 2) H = (P - sumInv(n + 1, P - 1)) % P;  // H_n = -sum_{n+1}^{P-1}
    else H = sumInv(1, n);
    ll ans = ((2 * ((n + 1) % P) % P - 4 * H % P) % P + P) % P;
    printf("%lld\n", ans);
    return 0;
}
