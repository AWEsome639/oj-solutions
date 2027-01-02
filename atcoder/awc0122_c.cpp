#include <cstdio>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M,Q;cin>>N>>M>>Q;
 vector<vector<int>>g(N);
 for(int i=0;i<M;i++){int u,v;cin>>u>>v;--u;--v;g[u].push_back(v);}
 vector<long long>cnt(N+2,0);
 const int INF=N+5;
 vector<int>dist(N);
 for(int s=0;s<N;s++){
   fill(dist.begin(),dist.end(),INF);
   queue<int>q;dist[s]=0;q.push(s);
   while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(dist[v]==INF){dist[v]=dist[u]+1;q.push(v);}}
   int mx=0;bool bad=false;
   for(int i=0;i<N;i++){if(dist[i]==INF){bad=true;break;}if(dist[i]>mx)mx=dist[i];}
   if(!bad)cnt[mx]++;
 }
 vector<long long>pre(N+2,0);
 for(int k=0;k<=N;k++)pre[k]=(k?pre[k-1]:0)+cnt[k];
 for(int i=0;i<Q;i++){int k;cin>>k;cout<<pre[min(k,N)]<<"\n";}
 return 0;}
