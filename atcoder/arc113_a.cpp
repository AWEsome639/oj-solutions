#include <cstdio>
int main(){
    long long K; if(scanf("%lld",&K)!=1) return 0;
    long long ans=0;
    for(long long a=1;a<=K;a++)
        for(long long b=1;b*a<=K;b++)
            ans += K/(a*b);
    printf("%lld\n",ans);
    return 0;
}
