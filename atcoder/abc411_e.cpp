#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll e){ll r=1;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<pair<ll,int>> ev;ev.reserve(6*N);
 for(int i=0;i<N;i++)for(int j=0;j<6;j++){ll a;scanf("%lld",&a);ev.push_back(make_pair(a,i));}
 sort(ev.begin(),ev.end());
 vector<int> cnt(N,0); ll prod=1; int zeros=N;
 ll inv6=pw(6,MOD-2); ll inv6N=pw(inv6,N);
 ll inv[7]; for(int k=1;k<=6;k++) inv[k]=pw(k,MOD-2);
 ll prevF=0, ans=0; size_t p=0;
 while(p<ev.size()){ size_t q=p; ll v=ev[p].first; while(q<ev.size()&&ev[q].first==v)q++;
   for(size_t k=p;k<q;k++){int d=ev[k].second; int old=cnt[d]; int nw=old+1; if(old==0){zeros--; prod=prod*nw%MOD;} else {prod=prod*nw%MOD*inv[old]%MOD;} cnt[d]=nw;}
   ll F = (zeros==0)? prod*inv6N%MOD : 0;
   ll diff=(F-prevF+MOD)%MOD;
   ans=(ans + (v%MOD)*diff)%MOD;
   prevF=F; p=q;
 }
 printf("%lld\n",ans);return 0;}
