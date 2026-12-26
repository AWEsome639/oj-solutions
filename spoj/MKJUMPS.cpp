#include <bits/stdc++.h>
using namespace std;
int R, C;
bool cell[10][10];
bool vis[10][10];
int totalCells, best;
int dr[8]={-2,-2,-1,-1,1,1,2,2};
int dc[8]={-1,1,-2,2,-2,2,-1,1};
int floodSeen[10][10], floodToken=0;
int countReach(int x, int y){
    // count unvisited valid cells reachable via knight moves through unvisited cells, starting from knight moves out of (x,y)
    floodToken++;
    int res=0;
    int sx[105], sy[105], top=0;
    for(int k=0;k<8;k++){
        int nx=x+dr[k], ny=y+dc[k];
        if(nx>=0&&nx<R&&ny>=0&&ny<C&&cell[nx][ny]&&!vis[nx][ny]&&floodSeen[nx][ny]!=floodToken){
            floodSeen[nx][ny]=floodToken; sx[top]=nx; sy[top]=ny; top++;
        }
    }
    while(top>0){
        top--; int cx=sx[top], cy=sy[top]; res++;
        for(int k=0;k<8;k++){
            int nx=cx+dr[k], ny=cy+dc[k];
            if(nx>=0&&nx<R&&ny>=0&&ny<C&&cell[nx][ny]&&!vis[nx][ny]&&floodSeen[nx][ny]!=floodToken){
                floodSeen[nx][ny]=floodToken; sx[top]=nx; sy[top]=ny; top++;
            }
        }
    }
    return res;
}
void dfs(int x, int y, int cnt){
    vis[x][y]=true;
    cnt++;
    if(cnt>best) best=cnt;
    if(best==totalCells){ vis[x][y]=false; return; }
    int reach=countReach(x,y);
    if(cnt+reach<=best){ vis[x][y]=false; return; }
    int cand[8][2]; int deg[8]; int m=0;
    for(int k=0;k<8;k++){
        int nx=x+dr[k], ny=y+dc[k];
        if(nx>=0&&nx<R&&ny>=0&&ny<C&&cell[nx][ny]&&!vis[nx][ny]){
            int d=0;
            for(int q=0;q<8;q++){
                int tx=nx+dr[q], ty=ny+dc[q];
                if(tx>=0&&tx<R&&ty>=0&&ty<C&&cell[tx][ty]&&!vis[tx][ty]) d++;
            }
            cand[m][0]=nx; cand[m][1]=ny; deg[m]=d; m++;
        }
    }
    // insertion sort by degree ascending (Warnsdorff)
    for(int i=1;i<m;i++){
        int cx=cand[i][0], cy=cand[i][1], cd=deg[i]; int j=i-1;
        while(j>=0 && deg[j]>cd){
            deg[j+1]=deg[j]; cand[j+1][0]=cand[j][0]; cand[j+1][1]=cand[j][1]; j--;
        }
        deg[j+1]=cd; cand[j+1][0]=cx; cand[j+1][1]=cy;
    }
    for(int i=0;i<m;i++){
        dfs(cand[i][0], cand[i][1], cnt);
    }
    vis[x][y]=false;
}
int main(){
    int n; int tc=0;
    while(scanf("%d",&n)==1 && n!=0){
        tc++;
        R=n; C=10;
        memset(cell,0,sizeof(cell));
        totalCells=0;
        for(int i=0;i<n;i++){
            int x,y; scanf("%d %d",&x,&y);
            for(int j=x;j<x+y && j<10;j++){ cell[i][j]=true; totalCells++; }
        }
        memset(vis,0,sizeof(vis));
        memset(floodSeen,0,sizeof(floodSeen));
        floodToken=0; best=0;
        if(cell[0][0]) dfs(0,0,0);
        int un=totalCells-best;
        printf("Case %d, %d %s can not be reached.\n", tc, un, un==1?"square":"squares");
    }
    return 0;
}
