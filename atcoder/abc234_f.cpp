#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll fact[5005],invfact[5005];
ll pw(ll b,ll e){ll r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){char S[5005];scanf("%s",S);int n=strlen(S);
 int cnt[26]={0};for(int i=0;i<n;i++)cnt[S[i]-'a']++;
 fact[0]=1;for(int i=1;i<=n;i++)fact[i]=fact[i-1]*i%MOD;
 invfact[n]=pw(fact[n],MOD-2);for(int i=n;i>0;i--)invfact[i-1]=invfact[i]*i%MOD;
 vector<ll> dp(n+1,0);dp[0]=1;int cur=0;
 for(int c=0;c<26;c++){if(!cnt[c])continue;int k=cnt[c];
   vector<ll> nd(n+1,0);
   for(int l=0;l<=cur;l++){if(!dp[l])continue;
     for(int j=0;j<=k;j++)nd[l+j]=(nd[l+j]+dp[l]*invfact[j])%MOD;}
   cur+=k;dp=nd;}
 ll ans=0;for(int l=1;l<=n;l++)ans=(ans+dp[l]*fact[l])%MOD;
 printf("%lld\n",ans);return 0;}
