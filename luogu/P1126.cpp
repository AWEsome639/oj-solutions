#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>
using namespace std;
int N,M;
int g[60][60];
int okV[60][60];
int dirOf(char c){ if(c=='E')return 0; if(c=='S')return 1; if(c=='W')return 2; return 3; }
int main(){
    if(scanf("%d %d",&N,&M)!=2)return 0;
    for(int i=1;i<=N;i++)for(int j=1;j<=M;j++){ if(scanf("%d",&g[i][j])!=1) return 0; }
    int r1,c1,r2,c2; char dch[4];
    if(scanf("%d %d %d %d %s",&r1,&c1,&r2,&c2,dch)!=5) return 0;
    int d0=dirOf(dch[0]);
    // 顶点 (i,j)：四周 4 个格子 (i..i+1, j..j+1)（1-based 格子号）都必须是空地且在界内
    memset(okV,0,sizeof(okV));
    for(int i=0;i<=N;i++)for(int j=0;j<=M;j++){
        bool ok=true;
        for(int x=i;x<=i+1 && ok;x++)for(int y=j;y<=j+1;y++){
            if(x<1||x>N||y<1||y>M){ ok=false; break; }
            if(g[x][y]==1){ ok=false; break; }
        }
        okV[i][j]=ok;
    }
    int si=r1, sj=c1;
    int ti=r2, tj=c2;
    // BFS：状态 (i,j,dir)
    static int dist[52][52][4];
    memset(dist,-1,sizeof(dist));
    queue<array<int,3>> q;
    if(si>=0&&si<=N&&sj>=0&&sj<=M&&okV[si][sj]){ dist[si][sj][d0]=0; q.push({si,sj,d0}); }
    const int dx[4]={0,1,0,-1};
    const int dy[4]={1,0,-1,0};
    int ans=-1;
    while(!q.empty()){
        auto cur=q.front(); q.pop();
        int i=cur[0], j=cur[1], d=cur[2];
        int cd=dist[i][j][d];
        if(i==ti && j==tj){ ans=cd; break; }
        // 转向
        for(int k=0;k<2;k++){
            int nd=(d + (k==0? 1:3))%4;
            if(dist[i][j][nd]<0){ dist[i][j][nd]=cd+1; q.push({i,j,nd}); }
        }
        // 前进 1..3
        for(int step=1;step<=3;step++){
            int ni=i+dx[d]*step, nj=j+dy[d]*step;
            if(ni<0||ni>N||nj<0||nj>M) break;
            if(!okV[ni][nj]) break;
            if(dist[ni][nj][d]<0){ dist[ni][nj][d]=cd+1; q.push({ni,nj,d}); }
        }
    }
    printf("%d\n", ans);
    return 0;
}
