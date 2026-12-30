#include <cstdio>
int main(){
    long long a,b,c,k;
    if(scanf("%lld %lld %lld %lld",&a,&b,&c,&k)!=4) return 0;
    long long ans = (k%2==0)? (a-b) : (b-a);
    printf("%lld\n",ans);
    return 0;
}
