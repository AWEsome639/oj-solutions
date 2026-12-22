#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;map<ll,ll> mp;for(int i=0;i<N;i++){ll a;scanf("%lld",&a);mp[a]++;}vector<ll> g;g.reserve(mp.size());for(map<ll,ll>::iterator it=mp.begin();it!=mp.end();++it)g.push_back(it->first*it->second);
 sort(g.begin(),g.end(),greater<ll>());ll total=0;for(size_t i=0;i<g.size();i++)total+=g[i];ll save=0;int lim=min((int)g.size(),K);for(int i=0;i<lim;i++)save+=g[i];printf("%lld\n",total-save);return 0;}
