#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int H,W; ll T; vector<string> g; int si,sj,gi,gj;
static ll cost(ll x){
  const ll INF=LLONG_MAX/4;
  vector<vector<ll>> d(H, vector<ll>(W, INF));
  priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
  d[si][sj]=0; pq.push({0,si*W+sj});
  int di[4]={1,-1,0,0}, dj[4]={0,0,1,-1};
  while(!pq.empty()){
    auto pr=pq.top(); pq.pop();
    ll cd=pr.first; int id=pr.second; int i=id/W, j=id%W;
    if(cd>d[i][j]) continue;
    for(int k=0;k<4;k++){
      int ni=i+di[k], nj=j+dj[k];
      if(ni<0||ni>=H||nj<0||nj>=W) continue;
      ll w = (g[ni][nj]=='#')? x : 1;
      if(cd+w<d[ni][nj]){ d[ni][nj]=cd+w; pq.push({cd+w, ni*W+nj}); }
    }
  }
  return d[gi][gj];
}
int main(){ if(!(cin>>H)) return 0; cin>>W>>T; g.resize(H); for(auto&s:g) cin>>s;
  for(int i=0;i<H;i++) for(int j=0;j<W;j++){ if(g[i][j]=='S'){si=i;sj=j;} if(g[i][j]=='G'){gi=i;gj=j;} }
  ll lo=1, hi=T, ans=1;
  while(lo<=hi){ ll mid=(lo+hi)/2; if(cost(mid)<=T){ ans=mid; lo=mid+1; } else hi=mid-1; }
  cout<<ans<<endl;
  return 0; }
