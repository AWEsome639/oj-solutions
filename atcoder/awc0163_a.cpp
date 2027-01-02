#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; ll M, K;
    if(scanf("%d %lld %lld",&N,&M,&K)!=3) return 0;
    ll total = 0;
    for(int i=0;i<N;i++){
        ll a; scanf("%lld",&a);
        total += (a + K - 1) / K;
    }
    ll ans = total - M;
    if(ans < 0) ans = 0;
    printf("%lld\n", ans);
    return 0;
}
