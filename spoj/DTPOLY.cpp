#include <cstdio>
#include <vector>
using namespace std;
const long long MOD=1000000000LL;
int primes[200]={0};int np=0;
void sieve(){ char c[300]; for(int i=0;i<300;i++) c[i]=1;
  for(int i=2;i<300;i++) if(c[i]){ primes[np++]=i; for(int j=i*i;j<300;j+=i) c[j]=0; } }
long long vpfact(int a,int p){ long long s=0; while(a){ a/=p; s+=a; } return s; }
int main(){ sieve();
  int n,K; if(scanf("%d %d",&n,&K)!=2) return 0;
  if(K==1){ printf("1\n"); return 0; }
  if(n<3 || K>n-2){ printf("-1\n"); return 0; }
  int a1=n-3, b1=K-1, a2=n+K-2, b2=K-1;
  vector<long long> e(np,0);
  for(int i=0;i<np;i++){ int p=primes[i];
    e[i] = vpfact(a1,p)-vpfact(b1,p)-vpfact(a1-b1,p)
         + vpfact(a2,p)-vpfact(b2,p)-vpfact(a2-b2,p);
    int t=K; while(t%p==0){ e[i]--; t/=p; } }
  long long ans=1%MOD;
  for(int i=0;i<np;i++){ long long p=primes[i], k=e[i];
    while(k>0){ ans=ans*p%MOD; k--; } }
  printf("%lld\n", ans%MOD);
  return 0;
}
