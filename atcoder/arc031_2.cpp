#include <cstdio>
#include <vector>
int h,w=10;
char g[10][11];
int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
bool vis[10][10];
void dfs(int i,int j){vis[i][j]=true;
for(int d=0;d<4;d++){int ni=i+dx[d],nj=j+dy[d];
if(ni>=0&&ni<10&&nj>=0&&nj<10&&!vis[ni][nj]&&g[ni][nj]=='o')dfs(ni,nj);}}
bool check(){for(int i=0;i<10;i++)for(int j=0;j<10;j++)vis[i][j]=false;
int si=-1,sj=-1;for(int i=0;i<10;i++)for(int j=0;j<10;j++)if(g[i][j]=='o'&&si<0){si=i;sj=j;}
if(si<0)return false;
dfs(si,sj);
for(int i=0;i<10;i++)for(int j=0;j<10;j++)if(g[i][j]=='o'&&!vis[i][j])return false;
return true;}
int main(){for(int i=0;i<10;i++)if(scanf("%s",g[i])!=1)return 0;
for(int i=0;i<10;i++)for(int j=0;j<10;j++){
  if(g[i][j]=='x'){g[i][j]='o';bool ok=check();g[i][j]='x';if(ok){printf("YES\n");return 0;}}
}
printf("NO\n");return 0;}
