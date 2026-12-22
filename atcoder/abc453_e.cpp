#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>dA(N+3,0),dB(N+3,0),dX(N+3,0);
 for(int i=0;i<N;i++){int L,R;scanf("%d %d",&L,&R);dA[L]++;dA[R+1]--;int l2=N-R,r2=N-L;dB[l2]++;dB[r2+1]--;int lo=max(L,l2),hi=min(R,r2);if(lo<=hi){dX[lo]++;dX[hi+1]--;}}
 vector<ll> fact(N+1),invf(N+1);fact[0]=1;for(int i=1;i<=N;i++)fact[i]=fact[i-1]*i%MOD;invf[N]=pw(fact[N],MOD-2);for(int i=N;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 ll ans=0;int ca=0,cb=0,cx=0;
 for(int k=1;k<=N-1;k++){ca+=dA[k];cb+=dB[k];cx+=dX[k];int neither=N-ca-cb+cx;if(neither>0)continue;int onlyA=ca-cx;int need=k-onlyA;if(need<0||need>cx)continue;ll ways=fact[cx]*invf[need]%MOD*invf[cx-need]%MOD;ans=(ans+ways)%MOD;}
 printf("%lld\n",ans);return 0;}
