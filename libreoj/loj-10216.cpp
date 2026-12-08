// LibreOJ #10216 「一本通 6.4 练习 2」五指山
// 模型：求最小非负整数 k 使  x + k*d ≡ y (mod n)  ⟺  d*k ≡ c (mod n)，c=(y-x) mod n
// 解法：g=gcd(d,n)；g∤c ⇒ Impossible；否则解集为单剩余类 mod (n/g)，取最小非负代表。
// C++14，手写 exgcd / gcd，乘法用 __int128 防溢出，无任何静默 clamp。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a < 0 ? -a : a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

static ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

// 非负取模，仅对已知正模数调用；语义等价于数学上的最小非负剩余。
static ll modnorm(ll v, ll m) {
    v %= m;
    if (v < 0) v += m;
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ll n, d, x, y;
        cin >> n >> d >> x >> y;

        ll c = modnorm(y - x, n);          // c ∈ [0, n)
        ll g = gcdll(d, n);                // g ≥ 1（n>0）

        if (c % g != 0) {                  // 充要条件：g | c
            cout << "Impossible\n";
            continue;
        }
        // d1*k ≡ c1 (mod n1)，gcd(d1,n1)=1 ⇒ k ≡ c1 * d1^{-1} (mod n1)
        ll n1 = n / g, d1 = d / g, c1 = c / g;
        ll inv, t;
        exgcd(d1, n1, inv, t);             // inv = d1^{-1} mod n1（可能为负）
        ll k = (ll)((__int128)modnorm(inv, n1) * c1 % n1);  // 解集的最小非负代表
        k = modnorm(k, n1);
        cout << k << "\n";
    }
    return 0;
}
