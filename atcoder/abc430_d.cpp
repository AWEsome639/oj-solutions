#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=4000000000000000000LL;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>X(N+1);for(int i=1;i<=N;i++)scanf("%lld",&X[i]);
 vector<pair<ll,int>> v;v.reserve(N+1);v.push_back(make_pair(0LL,0));for(int i=1;i<=N;i++)v.push_back(make_pair(X[i],i));sort(v.begin(),v.end());
 vector<ll> a(N+1);vector<int> pos(N+1),prv(N+1),nxt(N+1);for(int i=0;i<=N;i++){a[i]=v[i].first;int who=v[i].second;if(who>=1)pos[who]=i;prv[i]=i-1;nxt[i]=(i<N)?i+1:-1;}
 vector<ll> d(N+1,0);ll total=0;
 for(int i=0;i<=N;i++){ll best=INF;if(prv[i]>=0)best=min(best,a[i]-a[prv[i]]);if(nxt[i]>=0)best=min(best,a[nxt[i]]-a[i]);if(best==INF)best=0;d[i]=best;total+=best;}
 vector<ll> ans(N+1);
 for(int i=N;i>=1;i--){int idx=pos[i];ans[i]=total;int p=prv[idx],s=nxt[idx];
   total-=d[idx];
   if(p>=0){ll best=INF;if(prv[p]>=0)best=min(best,a[p]-a[prv[p]]);if(s>=0)best=min(best,a[s]-a[p]);if(best==INF)best=0;total+=best-d[p];d[p]=best;}
   if(s>=0){ll best=INF;if(p>=0)best=min(best,a[s]-a[p]);if(nxt[s]>=0)best=min(best,a[nxt[s]]-a[s]);if(best==INF)best=0;total+=best-d[s];d[s]=best;}
   if(p>=0)nxt[p]=s;if(s>=0)prv[s]=p;
 }
 string out;out.reserve(N*12);for(int i=1;i<=N;i++){out+=to_string(ans[i]);out+='\n';}fwrite(out.data(),1,out.size(),stdout);return 0;}
