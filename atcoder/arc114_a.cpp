#include <cstdio>
int primes[15]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
int main(){int n;if(scanf("%d",&n)!=1)return 0;int a[50];for(int i=0;i<n;i++)scanf("%d",&a[i]);
long long best=-1;
for(int m=1;m<(1<<15);m++){
  long long prod=1;bool over=false;
  for(int b=0;b<15;b++)if(m>>b&1){prod*=primes[b];if(prod>1000000000000000000LL){over=true;break;}}
  if(over)continue;
  bool ok=true;
  for(int i=0;i<n&&ok;i++){bool hit=false;for(int b=0;b<15;b++)if((m>>b&1)&&a[i]%primes[b]==0){hit=true;break;}if(!hit)ok=false;}
  if(ok&&(best<0||prod<best))best=prod;
}
printf("%lld\n",best);return 0;}
