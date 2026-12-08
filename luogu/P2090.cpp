#include <cstdio>
#include <algorithm>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;
long long best=-1;
for(long long b=1;b<=n;b++){long long a=n,c=b,steps=0;bool ok=true;
 while(true){
  if(a==1&&c==1)break;
  if(a<0||c<0||(a==0)||(c==0)||(a==c)){ok=false;break;}
  if(a<c)std::swap(a,c);
  long long dd=a-c;if(dd==0){ok=false;break;}
  long long k=(a-1)/c;if(k<1)k=1;
  steps+=k;a-=k*c;
  if(steps>1500000){ok=false;break;}}
 if(ok&&(best<0||steps<best))best=steps;}
printf("%lld\n",best);return 0;}
