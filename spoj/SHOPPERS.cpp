#include <cstdio>
static int like[13];
static long long dp[8200], ndp[8200];
int main(){ int T; if(scanf("%d",&T)!=1) return 0;
 while(T--){ int N,M,K; scanf("%d %d %d",&N,&M,&K);
  for(int i=0;i<N;i++){ like[i]=0; char s[32]; scanf("%s",s); for(int j=0;j<M;j++) if(s[j]=='1') like[i]|=1<<j; }
  int NS=1<<N; for(int i=0;i<NS;i++) dp[i]=0; dp[0]=1;
  for(int j=0;j<M;j++){ for(int i=0;i<NS;i++) ndp[i]=dp[i];
   for(int mask=0;mask<NS;mask++){ if(!dp[mask]) continue;
    for(int s=0;s<N;s++){ if(mask>>s&1) continue; if(!(like[s]>>j&1)) continue; ndp[mask|(1<<s)] += dp[mask]; } }
   for(int i=0;i<NS;i++) dp[i]=ndp[i]; }
  long long ans=0; for(int mask=0;mask<NS;mask++){ int pc=__builtin_popcount(mask); if(pc==K) ans+=dp[mask]; }
  printf("%lld\n", ans);
 }
 return 0;}
