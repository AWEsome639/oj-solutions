#include <cstdio>
#include <queue>
#include <algorithm>
using namespace std;
char g[25][25];int d[25][25];
int main(){int H,W;scanf("%d %d",&H,&W);for(int i=0;i<H;i++)scanf("%s",g[i]);
 int ans=0;
 int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
 for(int si=0;si<H;si++)for(int sj=0;sj<W;sj++){
  if(g[si][sj]=='#')continue;
  for(int i=0;i<H;i++)for(int j=0;j<W;j++)d[i][j]=-1;
  queue<pair<int,int>> q;q.push(make_pair(si,sj));d[si][sj]=0;
  while(!q.empty()){pair<int,int> p=q.front();q.pop();
   for(int k=0;k<4;k++){int ni=p.first+dx[k],nj=p.second+dy[k];
    if(ni<0||nj<0||ni>=H||nj>=W)continue;if(g[ni][nj]=='#')continue;if(d[ni][nj]>=0)continue;
    d[ni][nj]=d[p.first][p.second]+1;q.push(make_pair(ni,nj));}}
  for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(d[i][j]>ans)ans=d[i][j];
 }
 printf("%d\n",ans);return 0;}
