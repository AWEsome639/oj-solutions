#include <bits/stdc++.h>
using namespace std;
vector<pair<int,long long>> g[100005];
int main(){int N;scanf("%d",&N);vector<long long>x(N+1);for(int i=1;i<=N;i++)scanf("%lld",&x[i]);
 for(int i=0;i<N-1;i++){int u,v;long long w;scanf("%d %d %lld",&u,&v,&w);g[u].push_back(make_pair(v,w));g[v].push_back(make_pair(u,w));}
 vector<int> par(N+1,0);vector<long long> pw(N+1,0);vector<int> order;order.reserve(N);
 vector<int> st;st.push_back(1);par[1]=-1;
 while(!st.empty()){int u=st.back();st.pop_back();order.push_back(u);for(size_t k=0;k<g[u].size();k++){int v=g[u][k].first;if(v!=par[u]){par[v]=u;pw[v]=g[u][k].second;st.push_back(v);}}}
 long long ans=0;vector<long long> sub=x;
 for(int i=N-1;i>=1;i--){int u=order[i];ans+=pw[u]*llabs(sub[u]);sub[par[u]]+=sub[u];}
 printf("%lld\n",ans);return 0;}
