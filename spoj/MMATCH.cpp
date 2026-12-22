#include <bits/stdc++.h>
using namespace std;
int L,B;vector<vector<int>> adj;vector<int> matchB;vector<char> vis;
static bool dfs(int u){for(int v:adj[u]){if(vis[v])continue;vis[v]=1;if(matchB[v]==0||dfs(matchB[v])){matchB[v]=u;return true;}}return false;}
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){scanf("%d %d",&L,&B);adj.assign(L+1,{});int c,b;while(scanf("%d %d",&c,&b)==2&&(c||b)){if(c>=1&&c<=L&&b>=1&&b<=B)adj[c].push_back(b);}matchB.assign(B+1,0);int ans=0;for(int u=1;u<=L;u++){vis.assign(B+1,0);if(dfs(u))ans++;}printf("%d\n",ans);}return 0;}
