#include <cstdio>
int main(){
  long long H; scanf("%lld",&H);
  long long ans=0;
  while(H>0){ ans=ans*2+1; H/=2; }
  printf("%lld\n",ans);
  return 0;
}
