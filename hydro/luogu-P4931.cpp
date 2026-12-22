#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 vector<int> qs(2*(size_t)T);int maxN=0;
 for(int i=0;i<T;i++){int n,k;scanf("%d %d",&n,&k);qs[2*i]=n;qs[2*i+1]=k;if(n>maxN)maxN=n;}
 vector<int> fact(maxN+1),invfact(maxN+1),D(maxN+2,0),pw2(maxN+1);
 fact[0]=1;for(int i=1;i<=maxN;i++)fact[i]=(ll)fact[i-1]*i%MOD;
 invfact[maxN]=(int)pw(fact[maxN],MOD-2);for(int i=maxN;i>=1;i--)invfact[i-1]=(ll)invfact[i]*i%MOD;
 pw2[0]=1;for(int i=1;i<=maxN;i++)pw2[i]=(pw2[i-1]*2LL)%MOD;
 D[0]=1;if(maxN>=1)D[1]=0;
 for(int m=1;m<maxN;m++){
   ll c1=(4LL*m%MOD)*((m+1)%MOD)%MOD;
   ll c2=8LL*(m%MOD)%MOD*(m%MOD)%MOD*((m+1)%MOD)%MOD;
   D[m+1]=(int)((c1*D[m]+c2*D[m-1])%MOD);
 }
 string out;
 for(int i=0;i<T;i++){int n=qs[2*i],k=qs[2*i+1];int m=n-k;
   ll ans=(ll)fact[n]*fact[n]%MOD;
   ans=ans*invfact[k]%MOD;ans=ans*invfact[m]%MOD*invfact[m]%MOD;
   ans=ans*pw2[k]%MOD;ans=ans*D[m]%MOD;
   out+=to_string(ans);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
