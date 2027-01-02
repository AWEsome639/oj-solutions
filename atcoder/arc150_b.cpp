#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    int T;
    if(scanf("%d", &T) != 1) return 0;
    while(T--){
        ll A, B;
        scanf("%lld %lld", &A, &B);
        ll ans = LLONG_MAX / 4;
        auto cost = [&](ll k){
            ll y = (k - B % k) % k;
            ll v = (k - A) + y;
            if(v < ans) ans = v;
        };
        if(A <= 200000){
            ll hi = A + 200000;
            for(ll k = A; k <= hi; ++k) cost(k);
        } else {
            ll qmax = B / A + 3;
            if(qmax > 200000) qmax = 200000;
            for(ll q = 1; q <= qmax; ++q){
                ll k = (B + q - 1) / q;
                if(k < A) k = A;
                cost(k);
            }
            cost(A);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
