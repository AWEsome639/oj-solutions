#include <cstdio>
#include <queue>
#include <vector>
int main(){ int R,C; if(scanf("%d %d",&R,&C)!=2) return 0;
 int sy,sx,gy,gx; scanf("%d %d",&sy,&sx); scanf("%d %d",&gy,&gx);
 static char buf[55]; std::vector<std::vector<char>> g(R, std::vector<char>(C));
 for(int i=0;i<R;i++){ scanf("%s",buf); for(int j=0;j<C;j++) g[i][j]=buf[j]; }
 std::vector<std::vector<int>> d(R, std::vector<int>(C,-1));
 std::queue<std::pair<int,int>> q; d[sy-1][sx-1]=0; q.push({sy-1,sx-1});
 int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
 while(!q.empty()){ auto p=q.front(); q.pop(); int cy=p.first, cx=p.second;
  for(int k=0;k<4;k++){ int ny=cy+dy[k], nx=cx+dx[k];
   if(ny<0||ny>=R||nx<0||nx>=C) continue; if(g[ny][nx]=='#') continue; if(d[ny][nx]!=-1) continue;
   d[ny][nx]=d[cy][cx]+1; q.push({ny,nx}); } }
 printf("%d\n", d[gy-1][gx-1]); return 0;}
