#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<ll>A(N+1),B(M+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);for(int j=1;j<=M;j++)scanf("%lld",&B[j]);
 ll X=0;for(int i=1;i<=N;i++)X=(X+(A[i]%MOD)*(i%MOD))%MOD;
 vector<ll>suf(N+2,0);for(int i=N;i>=1;i--)suf[i]=(suf[i+1]+A[i])%MOD;
 int L=min(N,M);ll ans=0;
 for(int j=1;j<=L;j++){ll F=0;for(int t=j;t<=N;t+=j){F+=suf[t];if(F>=(1LL<<62))F%=MOD;}F%=MOD;ll S=(X-(ll)j%MOD*F)%MOD;if(S<0)S+=MOD;ans=(ans+(B[j]%MOD)*S)%MOD;}
 if(M>N){ll tail=0;for(int j=N+1;j<=M;j++)tail+=B[j];tail%=MOD;ans=(ans+tail*X)%MOD;}
 printf("%lld\n",ans);return 0;}
