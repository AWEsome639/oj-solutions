#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<int> par;
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,M;cin>>N>>M;vector<pair<ll,ll>>ch(N);
 for(int i=0;i<N;i++){cin>>ch[i].first>>ch[i].second;}
 sort(ch.begin(),ch.end());
 vector<ll>xs(N),cs(N);for(int i=0;i<N;i++){xs[i]=ch[i].first;cs[i]=ch[i].second;}
 par.resize(N+1);for(int i=0;i<=N;i++)par[i]=i;
 ll ans=0;
 for(int j=0;j<M;j++){ll L,R;cin>>L>>R;
  int idx=lower_bound(xs.begin(),xs.end(),L)-xs.begin();
  idx=find(idx);
  while(idx<N&&xs[idx]<=R){ans+=cs[idx];par[idx]=idx+1;idx=find(idx+1);}
 }
 cout<<ans<<endl;return 0;}
