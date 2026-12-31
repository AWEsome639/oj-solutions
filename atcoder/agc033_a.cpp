#include <cstdio>
#include <vector>
#include <queue>
#include <string>
#include <iostream>
int main(){int H,W;std::cin>>H>>W;std::vector<std::string> a(H);for(int i=0;i<H;i++)std::cin>>a[i];
std::vector<std::vector<int>> d(H,std::vector<int>(W,-1));
std::queue<std::pair<int,int>> q;
for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(a[i][j]=='#'){d[i][j]=0;q.push({i,j});}
int ans=0;int dx[4]={0,0,1,-1},dy[4]={1,-1,0,0};
while(!q.empty()){auto [x,y]=q.front();q.pop();if(d[x][y]>ans)ans=d[x][y];
 for(int k=0;k<4;k++){int nx=x+dx[k],ny=y+dy[k];if(nx<0||ny<0||nx>=H||ny>=W)continue;if(d[nx][ny]!=-1)continue;d[nx][ny]=d[x][y]+1;q.push({nx,ny});}}
printf("%d\n",ans);return 0;}