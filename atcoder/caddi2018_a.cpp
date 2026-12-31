#include <cstdio>
int main(){
  long long N,P;
  if(scanf("%lld %lld",&N,&P)!=2) return 0;
  long long ans=1; long long rem=P;
  for(long long p=2;p*p<=rem;p++){
    if(rem%p) continue;
    long long e=0;
    while(rem%p==0){ rem/=p; e++; }
    long long k=e/N;
    for(long long i=0;i<k;i++) ans*=p;
  }
  if(rem>1 && N==1) ans*=rem;
  printf("%lld\n",ans);
  return 0;
}
