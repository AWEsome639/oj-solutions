#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int n,m;static char g[85][85];static int id[85][85];static vector<int> adj[6405];static int mt[6405];static char vis[6405];
static bool dfs(int u){for(size_t i=0;i<adj[u].size();i++){int v=adj[u][i];if(vis[v])continue;vis[v]=1;
  if(mt[v]==-1||dfs(mt[v])){mt[v]=u;return true;}}return false;}
int main(){scanf("%d %d",&n,&m);for(int i=0;i<n;i++)scanf("%s",g[i]);
 int cnt2=0,free0=0,vc=0;
 for(int i=0;i<n;i++)for(int j=0;j<m;j++){
  if(g[i][j]=='2'){cnt2++;}
  else if(g[i][j]=='0'){
   bool blocked=false;
   int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
   for(int k=0;k<4;k++){int x=i+dx[k],y=j+dy[k];
    if(x>=0&&x<n&&y>=0&&y<m&&g[x][y]=='2'){blocked=true;break;}}
   if(!blocked){id[i][j]=++vc;free0++;}}
  else id[i][j]=0;}
 for(int i=0;i<n;i++)for(int j=0;j<m;j++){
  if(g[i][j]!='0'||id[i][j]==0)continue;
  if((i+j)%2)continue; // 只从左部连边
  int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
  for(int k=0;k<4;k++){int x=i+dx[k],y=j+dy[k];
   if(x>=0&&x<n&&y>=0&&y<m&&g[x][y]=='0'&&id[x][y]!=0&&((x+y)%2==1))
    adj[id[i][j]].push_back(id[x][y]);}}
 memset(mt,-1,sizeof(mt));
 int match=0;
 for(int u=1;u<=vc;u++){memset(vis,0,sizeof(vis));if(dfs(u))match++;}
 printf("%d\n",cnt2+free0-match);}
