#include <cstdio>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;
if(n%2)printf("0\n");
else{long long m=n/2,ans=0,p=5;
 while(p<=m){ans+=m/p;if(p>m/5)break;p*=5;}
 printf("%lld\n",ans);}
return 0;}
