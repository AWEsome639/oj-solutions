#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll A, M;

/* returns {A^n mod M, (1 + A + ... + A^{n-1}) mod M} */
pair<ll,ll> rec(ll n){
    if(n == 0) return make_pair(1 % M, 0 % M);
    if(n & 1){
        pair<ll,ll> p = rec(n - 1);
        return make_pair(((__int128)p.first * A) % M, (p.second + p.first) % M);
    }
    pair<ll,ll> p = rec(n / 2);
    ll p2 = (ll)((__int128)p.first * p.first % M);
    ll s2 = (ll)((__int128)p.second * ((1 + p.first) % M) % M);
    return make_pair(p2, s2);
}

int main(){
    ll X;
    if(scanf("%lld %lld %lld", &A, &X, &M) != 3) return 0;
    A %= M;
    pair<ll,ll> p = rec(X);
    printf("%lld\n", p.second % M);
    return 0;
}
