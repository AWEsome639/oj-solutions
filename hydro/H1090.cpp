#include <bits/stdc++.h>
using namespace std;
long long modpow(long long a, long long e, long long mod){
    long long r = 1 % mod; a %= mod;
    while(e){ if(e&1) r = (long long)((__int128)r*a%mod); a = (long long)((__int128)a*a%mod); e >>= 1; }
    return r;
}
int main(){
    long long n, m, p;
    if(!(cin >> n >> m >> p)) return 0;
    long long b = (n - 2) % p; if(b < 0) b += p;
    long long invn = modpow(n % p, p - 2, p);
    long long pwN = modpow(n % p, m - 1, p), pwB = 1 % p, ans = 0;
    for(long long j = 1; j <= m; ++j){
        ans = (ans + (long long)((__int128)((m - j + 1) % p) * pwN % p * pwB % p)) % p;
        pwN = (long long)((__int128)pwN * invn % p);
        pwB = (long long)((__int128)pwB * b % p);
    }
    printf("%lld\n", ans);
    return 0;
}
