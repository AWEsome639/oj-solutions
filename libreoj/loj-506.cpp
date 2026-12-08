#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
typedef long long ll;

static ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }

// size of image of u -> u^p on units modulo prime^s
static ll gunit(int prime, int s, ll p){
    if(prime == 2){
        if(s == 1) return 1;
        if(s == 2) return (p & 1) ? 2 : 1;
        ll t = 1LL << (s - 2);
        ll base = (p & 1) ? 2 : 1;
        return base * (t / gcdll(p, t));
    } else {
        ll phi = 1;
        for(int i = 0; i < s - 1; i++) phi *= prime;
        phi *= (prime - 1);
        return phi / gcdll(p, phi);
    }
}

int main(){
    ll p, q, n;
    if(scanf("%lld %lld %lld", &p, &q, &n) != 3) return 0;
    (void)q;
    long long ans = 1;
    ll m = n;
    for(ll d = 2; d * d <= m; d++){
        if(m % d) continue;
        int e = 0;
        while(m % d == 0){ m /= d; e++; }
        ll cnt = 1; // residue 0 from x = 0 (v = inf)
        for(long long j = 0; j < e; ){
            int s = e - (int)j;
            cnt += gunit((int)d, s, p);
            if(j == 0) j = p; else j += p;
        }
        ans *= cnt;
    }
    if(m > 1){
        // prime power p^1
        ll cnt = 1 + gunit((int)m, 1, p);
        ans *= cnt;
    }
    printf("%lld\n", ans);
    return 0;
}
