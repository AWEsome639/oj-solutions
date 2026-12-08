// P1454 圣诞夜的极光：n×m 点阵，'#' 为发光点；曼哈顿距离 <= 2 的两点属于同一图案，
// 求图案（连通块）个数。DFS/BFS 均可，邻居方向共 12 个（|dx|+|dy|<=2, 非零）。
#include <cstdio>
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    static char g[105][105];
    for(int i=0;i<n;i++) scanf("%s",g[i]);
    static int vis[105][105];
    int dx[12]={1,-1,0,0,2,-2,0,0,1,1,-1,-1};
    int dy[12]={0,0,1,-1,0,0,2,-2,1,-1,1,-1};
    static int qx[10005],qy[10005];
    int comps=0;
    for(int i=0;i<n;i++) for(int j=0;j<m;j++){
        if(g[i][j]!='#' || vis[i][j]) continue;
        comps++;
        int head=0,tail=0;
        qx[tail]=i; qy[tail]=j; tail++; vis[i][j]=1;
        while(head<tail){
            int x=qx[head], y=qy[head]; head++;
            for(int k=0;k<12;k++){
                int nx=x+dx[k], ny=y+dy[k];
                if(nx<0||nx>=n||ny<0||ny>=m) continue;
                if(vis[nx][ny] || g[nx][ny]!='#') continue;
                vis[nx][ny]=1; qx[tail]=nx; qy[tail]=ny; tail++;
            }
        }
    }
    printf("%d\n", comps);
    return 0;
}
