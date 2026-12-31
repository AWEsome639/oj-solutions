#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;
int N;
int fl[10][10][4]; /* 0=N 1=S 2=W 3=E */
int dist[10][10];
static int bfs(int sx,int sy,int tx,int ty){
    for(int i=0;i<N;i++)for(int j=0;j<N;j++)dist[i][j]=-1;
    queue<int> q;
    dist[sx][sy]=0; q.push(sx*N+sy);
    while(!q.empty()){
        int cur=q.front(); q.pop();
        int x=cur/N,y=cur%N;
        int dx[4]={0,0,-1,1}, dy[4]={1,-1,0,0};
        for(int d=0;d<4;d++){
            if(!fl[x][y][d]) continue;
            int nx=x+dx[d], ny=y+dy[d];
            if(nx<0||nx>=N||ny<0||ny>=N) continue;
            if(dist[nx][ny]!=-1) continue;
            dist[nx][ny]=dist[x][y]+1;
            q.push(nx*N+ny);
        }
    }
    return dist[tx][ty];
}
int main(){
    while(scanf("%d",&N)==1){
        if(N==0) break;
        for(int i=0;i<N;i++){
            int y=N-1-i;
            for(int x=0;x<N;x++){
                for(int d=0;d<4;d++) scanf("%d",&fl[x][y][d]);
            }
        }
        int P; scanf("%d",&P);
        while(P--){
            int x0,y0,x1,y1;
            scanf("%d %d %d %d",&x0,&y0,&x1,&y1);
            int r=bfs(x0,y0,x1,y1);
            if(r<0) printf("Impossible\n"); else printf("%d\n",r);
        }
        printf("\n");
    }
    return 0;
}
