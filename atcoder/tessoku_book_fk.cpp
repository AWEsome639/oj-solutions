#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
static ll pw(ll b,ll e){ ll r=1%MOD; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
  int N; long long P;
  if(scanf("%d %lld",&N,&P)!=2) return 0;
  map<ll,ll> cnt; ll zeros=0;
  for(int i=0;i<N;i++){
    unsigned long long a; scanf("%llu",&a);
    ll r=(ll)(a%MOD);
    cnt[r]++; if(r==0) zeros++;
  }
  if(P==0){
    ll ans=zeros*(ll)(N-zeros)+zeros*(zeros-1)/2;
    printf("%lld\n",ans); return 0;
  }
  ll ans=0;
  for(map<ll,ll>::iterator it=cnt.begin(); it!=cnt.end(); ++it){
    ll r=it->first, c=it->second;
    if(r==0) continue;
    ll s=P*pw(r,MOD-2)%MOD;
    if(s==r) ans+=c*(c-1)/2;
    else if(s>r){ map<ll,ll>::iterator jt=cnt.find(s); if(jt!=cnt.end()) ans+=c*jt->second; }
  }
  printf("%lld\n",ans);
  return 0;
}
