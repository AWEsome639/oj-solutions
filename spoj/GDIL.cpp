#include <cstdio>

static long long comb(long long t){
    if(t<0) return 0;
    return (t+1)*(t+2)*(t+3)/6;
}

int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        long long N,A,B,C;
        if(scanf("%lld %lld %lld %lld",&N,&A,&B,&C)!=4) break;
        long long ans = comb(N);
        ans -= comb(N-(A+1));
        ans -= comb(N-(B+1));
        ans -= comb(N-(C+1));
        ans += comb(N-(A+1)-(B+1));
        ans += comb(N-(A+1)-(C+1));
        ans += comb(N-(B+1)-(C+1));
        ans -= comb(N-(A+1)-(B+1)-(C+1));
        printf("%lld\n", ans);
    }
    return 0;
}
