#include <cstdio>
#include <vector>
#include <algorithm>
static const long long MOD=1000000007LL;
int main(){int T; if(scanf("%d",&T)!=1)return 0;
 std::vector<long long> f(10005,1), inv(10005,1);
 for(int i=1;i<=10000;i++) f[i]=f[i-1]*(long long)i%MOD;
 long long base=f[10000], e=MOD-2, pw=1; while(e>0){ if(e&1) pw=pw*base%MOD; base=base*base%MOD; e>>=1; }
 inv[10000]=pw; for(int i=10000;i>0;i--) inv[i-1]=inv[i]*(long long)i%MOD;
 for(int tc=1;tc<=T;tc++){int n,k; if(scanf("%d %d",&n,&k)!=2) break; std::vector<long long> a((size_t)n); for(int i=0;i<n;i++) scanf("%lld",&a[(size_t)i]); std::sort(a.begin(),a.end());
  long long ans=0; for(int i=k-1;i<n;i++){ long long c=f[i]*inv[k-1]%MOD*inv[i-(k-1)]%MOD; ans=(ans+(a[(size_t)i]%MOD)*c)%MOD; }
  printf("Case #%d: %lld\n", tc, ans%MOD);} return 0;}
