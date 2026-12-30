#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;
int main(){
  int n,b,w;
  while(scanf("%d",&n)==1 && n){
    scanf("%d %d",&b,&w);
    static int g[32][32];
    memset(g,0,sizeof g);
    for(int i=0;i<b;i++){int r,c;scanf("%d %d",&r,&c);g[r][c]=1;}
    for(int i=0;i<w;i++){int r,c;scanf("%d %d",&r,&c);g[r][c]=2;}
    static int vis[32][32]; memset(vis,0,sizeof vis);
    int sb=0,sw=0;
    int dr[4]={1,-1,0,0}, dc[4]={0,0,1,-1};
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(g[i][j]==0 && !vis[i][j]){
      int cnt=0; bool hb=false, hw=false;
      queue<pair<int,int> > q; q.push(make_pair(i,j)); vis[i][j]=1;
      while(!q.empty()){
        pair<int,int> p=q.front(); q.pop(); cnt++;
        for(int d=0;d<4;d++){
          int ni=p.first+dr[d], nj=p.second+dc[d];
          if(ni<1||ni>n||nj<1||nj>n) continue;
          if(g[ni][nj]==0){ if(!vis[ni][nj]){ vis[ni][nj]=1; q.push(make_pair(ni,nj)); } }
          else if(g[ni][nj]==1) hb=true; else hw=true;
        }
      }
      if(hb&&!hw) sb+=cnt; else if(hw&&!hb) sw+=cnt;
    }
    if(sb>sw) printf("Black wins by %d\n", sb-sw);
    else if(sw>sb) printf("White wins by %d\n", sw-sb);
    else printf("Draw\n");
  }
  return 0;
}
