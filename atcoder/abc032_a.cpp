#include <cstdio>
int main(){
    long long a,b,n; if(scanf("%lld %lld %lld",&a,&b,&n)!=3) return 0;
    long long x=a,y=b; while(y){ long long t=x%y; x=y; y=t; }
    long long g=x, l=a/g*b;
    long long ans=(n+l-1)/l*l;
    printf("%lld\n",ans);
    return 0;
}
