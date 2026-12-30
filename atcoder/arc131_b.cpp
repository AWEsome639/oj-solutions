#include <cstdio>
#include <string>
#include <vector>
int main(){
  int H,W; scanf("%d %d",&H,&W);
  std::vector<std::string> g(H);
  for(int i=0;i<H;i++){ char buf[705]; scanf("%s",buf); g[i]=buf; }
  int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
  for(int i=0;i<H;i++)for(int j=0;j<W;j++){
    if(g[i][j]!='.') continue;
    bool used[6]={false,false,false,false,false,false};
    for(int d=0;d<4;d++){
      int ni=i+dx[d], nj=j+dy[d];
      if(ni<0||ni>=H||nj<0||nj>=W) continue;
      char c=g[ni][nj];
      if(c!='.') used[c-'0']=true;
    }
    for(int c=1;c<=5;c++) if(!used[c]){ g[i][j]=(char)('0'+c); break; }
  }
  for(int i=0;i<H;i++) printf("%s\n",g[i].c_str());
  return 0;
}
