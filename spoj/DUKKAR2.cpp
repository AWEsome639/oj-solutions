#include <stdio.h>
typedef unsigned long long ull;
static const ull MOD=1000000007ULL;
int k;
long long a[1005];
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    long long P; scanf("%lld %d",&P,&k);
    for(int i=0;i<k;i++) scanf("%lld",&a[i]);   /* a[0] least significant */
    ull Pm=(ull)(P%MOD);
    ull val=0;                                  /* N mod MOD */
    ull Q=(Pm*((P+1)%MOD))%MOD*500000004ULL%MOD;  /* sum_{d=0}^{P-1}(d+1) = P(P+1)/2 */
    for(int i=k-1;i>=0;i--){ val=(val*Pm + (ull)(a[i]%MOD))%MOD; }
    ull total=val*((val+1)%MOD)%MOD*500000004ULL%MOD;  /* N(N+1)/2 : rows 0..N-1 have 1..N entries */
    /* powers of Q */
    static ull powQ[1005];
    powQ[0]=1; for(int i=1;i<=k;i++) powQ[i]=powQ[i-1]*Q%MOD;
    ull S=0, prefix=1;
    for(int i=k-1;i>=0;i--){
      ull hi=(ull)(a[i]%MOD);
      ull halfsum=hi*((hi+1)%MOD)%MOD*500000004ULL%MOD;   /* sum_{d<a_i}(d+1) */
      S=(S + prefix*halfsum%MOD*powQ[i])%MOD;
      prefix=prefix*((hi+1)%MOD)%MOD;
    }
    ull ans=(total + MOD - S)%MOD;
    printf("%llu\n",ans);
  }
  return 0;
}
