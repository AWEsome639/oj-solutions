#include <cstdio>
int main(){ long long n;
 while(scanf("%lld",&n)==1 && n>0){
  long long bal=0,tot=0; int ok=1;
  for(long long i=0;i<n;i++){ long long b; if(scanf("%lld",&b)!=1){ok=0;break;} bal+=b; tot += bal<0 ? -bal : bal; }
  if(!ok) break; printf("%lld\n",tot);
 }
 return 0;}
