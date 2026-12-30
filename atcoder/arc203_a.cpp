#include <cstdio>
typedef long long ll;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll n,m; scanf("%lld %lld",&n,&m);
        ll half=m/2;
        ll g1 = n*half;
        ll g2 = (m+1)/2 + (n-1)*half;
        ll best = g1>g2?g1:g2;
        printf("%lld\n", best);
    }
    return 0;
}
