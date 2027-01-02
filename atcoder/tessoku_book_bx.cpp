#include <bits/stdc++.h>
typedef long long ll;
int main(){int N,W,L,R;if(scanf("%d %d %d %d",&N,&W,&L,&R)!=4)return 0;
std::vector<int> X(N);for(int i=0;i<N;i++)scanf("%d",&X[i]);
std::sort(X.begin(),X.end());
const ll MOD=1000000007;
std::vector<ll> dp(N,0),pre(N+1,0);
// virtual bank at position 0 with dp=1
std::vector<int> pos;pos.push_back(0);for(int i=0;i<N;i++)pos.push_back(X[i]);
std::vector<ll> d2(N+1,0);d2[0]=1;pre[0]=0;
for(int i=1;i<=N;i++)pre[i]=(pre[i-1]+d2[i-1])%MOD;
for(int i=1;i<=N;i++){
 int lo=(int)(std::lower_bound(pos.begin(),pos.end(),pos[i]-R)-pos.begin());
 int hi=(int)(std::upper_bound(pos.begin(),pos.end(),pos[i]-L)-pos.begin())-1;
 if(hi>i-1)hi=i-1;
 ll s=0;
 if(lo<=hi){ s=(pre[hi+1]-pre[lo])%MOD; if(s<0)s+=MOD; }
 d2[i]=s; pre[i+1]=(pre[i]+d2[i])%MOD;
}
ll ans=0;
for(int i=1;i<=N;i++)if(W-X[i-1]>=L&&W-X[i-1]<=R)ans=(ans+d2[i])%MOD;
printf("%lld\n",ans);return 0;}
