#include <cstdio>
int main(){long long n;scanf("%lld",&n);long long ans=0,p=1;while(p<=n){long long hi=n/(p*10),cur=(n/p)%10,lo=n%p;ans+=hi*45*p;ans+=cur*(cur-1)/2*p;ans+=cur*(lo+1);p*=10;}printf("%lld\n",ans);return 0;}
