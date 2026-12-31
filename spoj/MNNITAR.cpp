#include <cstdio>
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll PHI = 1000000006LL;
// returns pair (F(k), F(k+1)) mod PHI with F(0)=0,F(1)=1
static void fib(ll k, ll &a, ll &b){
    if (k == 0){ a = 0; b = 1 % PHI; return; }
    ll x, y;
    fib(k >> 1, x, y);
    ll c = (__int128)x * ((2*y % PHI - x + PHI) % PHI) % PHI;
    ll d = (__int128)((__int128)x*x % PHI + (__int128)y*y % PHI) % PHI;
    if (k & 1){ a = d; b = (c + d) % PHI; }
    else { a = c; b = d; }
}
static ll pw(ll b, ll e){
    ll r = 1;
    while (e > 0){ if (e & 1) r = (__int128)r * b % MOD; b = (__int128)b * b % MOD; e >>= 1; }
    return r;
}
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--){
        ll n; scanf("%lld", &n);
        if (n == 0){ printf("1\n"); continue; }
        ll a, b;
        fib(n - 1, a, b);      // a = Fib(n), b = Fib(n+1) = f(n-1) under the problem's indexing
        printf("%lld\n", pw(2, b));
    }
    return 0;
}
