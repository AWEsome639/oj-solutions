#include <cstdio>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;long long ans=0;
for(long long p=2;p*p<=n;p++){if(n%p==0){int e=0;while(n%p==0){n/=p;e++;}int k=0;while((long long)(k+1)*(k+2)/2<=e)k++;ans+=k;}}
if(n>1)ans+=1;printf("%lld\n",ans);return 0;}
