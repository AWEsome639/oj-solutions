// LOJ 547 「LibreOJ β Round #7」匹配字符串
// 求长度 n 的 01 串中不含连续 m 个 1 的个数 mod 65537。
// 记 a_n：n<m 时 a_n=2^n；n>=m 时 a_n = a_{n-1}+...+a_{n-m}，等价 a_n = 2a_{n-1} - a_{n-m-1} (n>=m+1)，
// a_m = 2^m - 1。母函数 A(x) = (1-x^m)/(1-2x+x^{m+1})，故 a_n = c_n - c_{n-m}，
// c_t = Σ_{k>=0} (-1)^k C(t-mk,k) 2^{t-mk-k}。
// 分支：m>n 直接 2^n；n<=3e6 直接递推；m<=1144 用多项式快速幂 x^n mod (x^{m+1}-2x^m+1)；
// 否则用上面的闭式（项数 n/(m+1)，在 n,m<=6.87e10 下 <= 6e7）。
// 模数 65537 是素数且 2^32≡1，2 的幂按 mod 32 取；组合数用 Lucas。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef long long ll;
static const int P = 65537;

static ll fact[P], invfact[P];
static inline ll pw(ll a, ll e) { a%=P; ll r=1; while(e>0){ if(e&1) r=r*a%P; a=a*a%P; e>>=1;} return r; }
static void initFact() {
    fact[0]=1; for(int i=1;i<P;i++) fact[i]=fact[i-1]*i%P;
    invfact[P-1]=pw(fact[P-1],P-2);
    for(int i=P-1;i>=1;i--) invfact[i-1]=invfact[i]*i%P;
}
static inline ll Cdigit(int n,int k){ if(k<0||k>n) return 0; return fact[n]*invfact[k]%P*invfact[n-k]%P; }
static inline ll lucas(ll N, ll K) {
    if (K<0 || K>N) return 0;
    ll r=1;
    while (N>0 || K>0) {
        int n0=(int)(N%P), k0=(int)(K%P);
        if (k0>n0) return 0;
        r = r*Cdigit(n0,k0)%P;
        N/=P; K/=P;
    }
    return r;
}
static int pow2tab[32];
static inline int p2(ll e) { return pow2tab[(int)(e&31)]; }

int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    initFact();
    pow2tab[0]=1; for(int i=1;i<32;i++) pow2tab[i]=(int)((ll)pow2tab[i-1]*2%P);
    if (m > n) { printf("%d\n", p2(n)); return 0; }
    if (n <= 3000000) {
        vector<int> a((size_t)n+1);
        for (ll i = 0; i < m; i++) a[(size_t)i] = p2(i);
        a[(size_t)m] = (int)((p2(m) - 1 + P) % P);
        for (ll i = m+1; i <= n; i++)
            a[(size_t)i] = (int)((2LL*a[(size_t)i-1] - a[(size_t)(i-m-1)]) % P + P) % P;
        printf("%d\n", a[(size_t)n]);
        return 0;
    }
    if (m + 1 <= 1145) {
        // f(x) = x^{m+1} - 2x^m + 1, x^{m+1} = 2x^m - 1
        int d = (int)m + 1;
        vector<ll> res(d,0), base(d,0);
        res[0]=1;
        if (d>1) base[1]=1; else base[0]=0; // base = x (若 d=1 情况不会出现，m>=1 => d>=2)
        vector<ll> tmp(2*d,0);
        ll e = n;
        while (e>0) {
            if (e&1) {
                fill(tmp.begin(), tmp.end(), 0);
                for (int i=0;i<d;i++) if(res[i]) for (int j=0;j<d;j++) if(base[j])
                    tmp[i+j] = (tmp[i+j] + res[i]*base[j]) % P;
                for (int t=2*d-2; t>=d; t--) {
                    ll c=tmp[t];
                    if (!c) continue;
                    tmp[t]=0;
                    tmp[t-1] = (tmp[t-1] + 2*c) % P;
                    int idx = t-d;
                    tmp[idx] = (tmp[idx] - c % P + P) % P;
                }
                res.assign(tmp.begin(), tmp.begin()+d);
            }
            e>>=1;
            if (e) {
                fill(tmp.begin(), tmp.end(), 0);
                for (int i=0;i<d;i++) if(base[i]) for (int j=0;j<d;j++) if(base[j])
                    tmp[i+j] = (tmp[i+j] + base[i]*base[j]) % P;
                for (int t=2*d-2; t>=d; t--) {
                    ll c=tmp[t];
                    if (!c) continue;
                    tmp[t]=0;
                    tmp[t-1] = (tmp[t-1] + 2*c) % P;
                    int idx = t-d;
                    tmp[idx] = (tmp[idx] - c % P + P) % P;
                }
                base.assign(tmp.begin(), tmp.begin()+d);
            }
        }
        // a_i: i<m 时 2^i，i=m 时 2^m-1
        ll ans=0;
        for (int i=0;i<d;i++) {
            ll ai;
            if (i < (int)m) ai = p2(i);
            else ai = (p2(m) - 1 + P) % P;
            ans = (ans + res[i]*ai) % P;
        }
        printf("%d\n", (int)ans);
        return 0;
    }
    // 闭式：c_t = Σ_k (-1)^k C(t-mk,k) 2^{t-mk-k}
    auto cfun = [&](ll t)->ll {
        if (t < 0) return 0;
        ll s = 0; ll k = 0;
        while (true) {
            ll j = t - m*k;
            if (j < 0 || j < k) break;
            ll term = lucas(j, k) * p2(t - m*k - k) % P;
            if (k & 1) s = (s - term + P) % P;
            else s = (s + term) % P;
            k++;
        }
        return s;
    };
    ll ans = (cfun(n) - cfun(n-m) + P) % P;
    printf("%d\n", (int)ans);
    return 0;
}
