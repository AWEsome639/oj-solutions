// LOJ 2023 「AHOI / HNOI2017」抛硬币
// 答案 N = #{(i,j): i>j} = sum_{i>j} C(a,i)C(b,j) = sum_{m=0}^{a-1} C(a+b,m)
//   （用 Vandermonde: sum_j C(b,j)C(a,j+t) = C(a+b, a-t)）
// 令 S=a+b, d=a-b (0<=d<=1e4)：
//   S 奇数: N = 2^{S-1} + sum_{m=(S+1)/2}^{(S-1)/2+(d-1)/2} C(S,m)
//   S 偶数: N = (2^S - C(S,S/2))/2 + sum_{m=S/2}^{S/2+(d-2)/2} C(S,m)
// 只需 O(d) 个二项式系数，用 p^q (p=2,5) 的"去掉 p 因子阶乘 + Kummer 指数"算法
// 算 C(n,m) mod p^q，再 CRT 得 mod 10^k；相邻项用 (unit, p-指数) 递推。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

struct PP {
    ll p, q, mod;
    vector<int> pre;      // pre[r] = prod_{1<=i<=r, p!=|i} i  (mod mod)
    ll cyc;               // prod over one full period
    void init(ll p_, ll q_) {
        p = p_; q = q_; mod = 1;
        for (ll i = 0; i < q; i++) mod *= p;
        pre.assign((size_t)mod + 1, 1);
        for (ll i = 1; i <= mod; i++)
            pre[(size_t)i] = (int)((ll)pre[(size_t)(i - 1)] * (i % p ? i % mod : 1) % mod);
        cyc = pre[(size_t)mod];
    }
    ll pw(ll b, ll e) const {
        ll r = 1 % mod; b %= mod;
        while (e > 0) { if (e & 1) r = (lll)r * b % mod; b = (lll)b * b % mod; e >>= 1; }
        return r;
    }
    ll inv(ll x) const {  // x 与 p 互素
        // 扩展欧几里得
        ll a = x, b = mod, x0 = 1, x1 = 0;
        while (b) { ll t = a / b; a -= t * b; swap(a, b); x0 -= t * x1; swap(x0, x1); }
        x0 %= mod; if (x0 < 0) x0 += mod;
        return x0;
    }
    ll factNoP(ll n) const {  // prod_{i<=n, p!=|i} i  mod mod
        ll res = 1;
        while (n > 0) {
            res = (lll)res * pw(cyc, n / mod) % mod;
            res = (lll)res * pre[(size_t)(n % mod)] % mod;
            n /= p;
        }
        return res;
    }
    ll vp(ll n) const { ll s = 0; while (n) { n /= p; s += n; } return s; }
    ll binom(ll n, ll m) const {  // C(n,m) mod p^q
        if (m < 0 || m > n) return 0;
        ll e = vp(n) - vp(m) - vp(n - m);
        if (e >= q) return 0;
        ll r = (lll)factNoP(n) * inv(factNoP(m)) % mod * inv(factNoP(n - m)) % mod;
        r = (lll)r * pw(p, e) % mod;
        return r;
    }
};

// CRT: x = r2 (mod m2), x = r5 (mod m5), gcd(m2,m5)=1
static ll crt(ll r2, ll m2, ll r5, ll m5) {
    // t = (r5 - r2) * inv(m2 mod m5) mod m5
    ll a = m2 % m5, b = m5, x0 = 1, x1 = 0;
    while (b) { ll t = a / b; a -= t * b; swap(a, b); x0 -= t * x1; swap(x0, x1); }
    x0 %= m5; if (x0 < 0) x0 += m5;
    ll d = ((r5 - r2) % m5 + m5) % m5;
    ll t = (lll)d * x0 % m5;
    return r2 + m2 * t;
}

struct Rep { ll u, e; };  // 值 = u * p^e (mod p^q)

static Rep repOf(const PP& pp, ll n, ll m) {
    ll e = pp.vp(n) - pp.vp(m) - pp.vp(n - m);
    ll u = (lll)pp.factNoP(n) * pp.inv(pp.factNoP(m)) % pp.mod * pp.inv(pp.factNoP(n - m)) % pp.mod;
    return {u, e};
}
// C(n,m) -> C(n,m+1)
static Rep repNext(const PP& pp, Rep cur, ll n, ll m) {
    ll A = n - m, B = m + 1, ae = 0, be = 0;
    while (A % pp.p == 0) { A /= pp.p; ae++; }
    while (B % pp.p == 0) { B /= pp.p; be++; }
    ll u = (lll)cur.u * (A % pp.mod) % pp.mod * pp.inv(B % pp.mod) % pp.mod;
    return {u, cur.e + ae - be};
}
static ll repVal(const PP& pp, Rep r) {
    if (r.e >= pp.q) return 0;
    return (lll)r.u * pp.pw(pp.p, r.e) % pp.mod;
}
static ll powmod2(ll e, ll mod) {  // 2^e mod mod
    ll r = 1 % mod, b = 2 % mod;
    while (e > 0) { if (e & 1) r = (lll)r * b % mod; b = (lll)b * b % mod; e >>= 1; }
    return r;
}

int main() {
    // 缓存各 q 的 PP
    vector<PP> p2(12), p5(12);
    vector<char> have2(12, 0), have5(12, 0);
    auto get2 = [&](int q) -> PP& { if (!have2[q]) { p2[q].init(2, q); have2[q] = 1; } return p2[q]; };
    auto get5 = [&](int q) -> PP& { if (!have5[q]) { p5[q].init(5, q); have5[q] = 1; } return p5[q]; };

    ll a, b; int k;
    while (scanf("%lld %lld %d", &a, &b, &k) == 3) {
        if (a < b) swap(a, b);          // 题面保证 b <= a <= b+10000
        ll S = a + b, d = a - b;
        ll M = 1; for (int i = 0; i < k; i++) M *= 10;
        PP &q2 = get2(k), &q5 = get5(k);
        ll ans = 0;
        int cnt; ll m0;
        if (S & 1) {
            ans = powmod2(S - 1, M);
            m0 = (S + 1) / 2;
            cnt = (int)((d - 1) / 2);
        } else {
            PP &q2b = get2(k + 1);
            ll m2b = q2b.mod, m5 = q5.mod;
            ll mm = m2b * m5;  // = 2 * 10^k
            ll c2 = q2b.binom(S, S / 2);
            ll c5 = q5.binom(S, S / 2);
            ll cval = crt(c2, m2b, c5, m5) % mm;
            ll p2S = powmod2(S, mm);
            ll T = ((p2S - cval) % mm + mm) % mm;
            if (T & 1) T += mm;  // 理论上 T 必为偶数
            ans = (T / 2) % M;
            m0 = S / 2;
            cnt = (int)(d / 2);
        }
        if (cnt > 0) {
            Rep r2 = repOf(q2, S, m0), r5 = repOf(q5, S, m0);
            ll mm = q2.mod * q5.mod;  // 2^k*5^k = 10^k
            for (int t = 0; t < cnt; t++) {
                if (t > 0) { r2 = repNext(q2, r2, S, m0 + t - 1); r5 = repNext(q5, r5, S, m0 + t - 1); }
                ll v2 = repVal(q2, r2), v5 = repVal(q5, r5);
                ll v = crt(v2, q2.mod, v5, q5.mod) % mm;
                ans = (ans + v) % M;
            }
        }
        ans %= M; if (ans < 0) ans += M;
        // 输出恰好 k 位
        char buf[16]; int len = 0;
        ll t = ans;
        for (int i = 0; i < k; i++) { buf[len++] = char('0' + t % 10); t /= 10; }
        for (int i = len - 1; i >= 0; i--) putchar(buf[i]);
        putchar('\n');
    }
    return 0;
}
