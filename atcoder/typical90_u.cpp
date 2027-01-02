#include <bits/stdc++.h>
using namespace std;
int N,M;
vector<vector<int>> g,rg;
vector<char> vis;
vector<int> order;
int main(){scanf("%d %d",&N,&M);g.assign(N+1,{});rg.assign(N+1,{});
 for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);rg[b].push_back(a);}
 vis.assign(N+1,0);
 // iterative dfs for finish order
 for(int s=1;s<=N;s++){
   if(vis[s])continue;
   vector<pair<int,size_t>> st;st.push_back({s,0});vis[s]=1;
   while(!st.empty()){
     int v=st.back().first;size_t&i=st.back().second;
     if(i<g[v].size()){int to=g[v][i++];if(!vis[to]){vis[to]=1;st.push_back({to,0});}}
     else{order.push_back(v);st.pop_back();}
   }
 }
 reverse(order.begin(),order.end());
 vis.assign(N+1,0);
 long long ans=0;
 for(int s:order){
   if(vis[s])continue;
   long long cnt=0;vector<int> st{s};vis[s]=1;
   while(!st.empty()){int v=st.back();st.pop_back();cnt++;
     for(int to:rg[v])if(!vis[to]){vis[to]=1;st.push_back(to);}}
   ans+=cnt*(cnt-1)/2;
 }
 printf("%lld\n",ans);return 0;}
