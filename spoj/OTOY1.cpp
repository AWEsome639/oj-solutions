#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
static const ll MOD=1000000007LL;
static int primes[505];
static ll dp[501][501];      // dp[P][m] = h_m(p1..pP)
static ll prodPm1[501];      // prod_{i<=P}(p_i-1)
static ll ppow[501];
int main(){
  // sieve first 500 primes
  vector<char> comp(4001,0); int cnt=0;
  for(int i=2;i<=4000&&cnt<500;i++){ if(!comp[i]){ primes[++cnt]=i; for(ll j=(ll)i*i;j<=4000;j+=i) comp[j]=1; } }
  dp[0][0]=1;
  prodPm1[0]=1;
  for(int i=1;i<=500;i++){
    prodPm1[i]=prodPm1[i-1]*((primes[i]-1+MOD)%MOD)%MOD;
    ppow[0]=1;
    for(int t=1;t<=500;t++) ppow[t]=ppow[t-1]*primes[i]%MOD;
    for(int m=0;m<=500;m++){
      ll s=0;
      for(int t=0;t<=m;t++) s=(s+ppow[t]*dp[i-1][m-t])%MOD;
      dp[i][m]=s;
    }
  }
  int T; if(scanf("%d",&T)!=1) return 0;
  for(int cs=1;cs<=T;cs++){
    int K,P; scanf("%d %d",&K,&P);
    ll ans=dp[P][K-P]*prodPm1[P]%MOD;
    printf("Case %d: %lld\n", cs, ans);
  }
  return 0;
}
