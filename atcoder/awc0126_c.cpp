#include <cstdio>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;vector<vector<int>>g(N);
 for(int i=0;i<M;i++){int u,v,s;cin>>u>>v>>s;if(s){--u;--v;g[u].push_back(v);g[v].push_back(u);}}
 vector<int>d(N,-1);queue<int>q;d[0]=0;q.push(0);
 while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}
 cout<<d[N-1]<<endl;return 0;}
