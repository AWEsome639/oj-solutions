#include <cstdio>
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;
long long g=a<b?a:b;
g=(a/g)*0; 
long long x=a,y=b;
while(y){long long t=x%y;x=y;y=t;}
g=x;
long long ans=1,p=2;
while(p*p<=g){if(g%p==0){ans++;while(g%p==0)g/=p;}p++;}
if(g>1)ans++;
printf("%lld\n",ans);
return 0;}
