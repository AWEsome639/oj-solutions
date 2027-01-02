#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int main(){ll H,W;int N;scanf("%lld %lld %d",&H,&W,&N);
 vector<pair<ll,ll>> d(N);
 for(int i=0;i<N;i++)scanf("%lld %lld",&d[i].first,&d[i].second);
 sort(d.begin(),d.end());
 vector<ll> cL,cB;
 int i=0;
 while(i<N){int j=i;vector<ll> cols;
   while(j<N&&d[j].first==d[i].first){cols.push_back(d[j].second);j++;}
   int k=cols.size();
   ll best=INF;
   for(int t=0;t<=k;t++){ll c=0;
     if(t>0)c+=2*(cols[t-1]-1);
     if(t<k)c+=2*(W-cols[t]);
     best=min(best,c);}
   cB.push_back(best);
   cL.push_back(2*(cols[k-1]-1));
   i=j;}
 ll base=0;for(ll v:cB)base+=v;
 ll sumL=0;for(ll v:cL)sumL+=v;
 ll ans=sumL;
 vector<ll> g;for(ll v:cB)g.push_back(v-(W-1));
 sort(g.rbegin(),g.rend());
 ll pref=0;
 for(size_t t=0;t<g.size();t++){pref+=g[t];int k=t+1;
   if(k%2==0)ans=min(ans,base-pref);}
 printf("%lld\n",ans);return 0;}
