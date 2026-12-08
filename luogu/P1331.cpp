#include <cstdio>
#include <vector>
#include <string>
#include <queue>
using namespace std;
int main(){
    int R,C;
    if(scanf("%d %d",&R,&C)!=2)return 0;
    vector<string> g(R);
    char buf[2000];
    for(int i=0;i<R;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
    vector<vector<char>> vis(R, vector<char>(C,0));
    int ships=0;
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    for(int i=0;i<R;i++)for(int j=0;j<C;j++){
        if(g[i][j]=='#' && !vis[i][j]){
            // BFS 求连通块，同时记录边界
            queue<pair<int,int>> q; q.push({i,j}); vis[i][j]=1;
            int minR=i,maxR=i,minC=j,maxC=j,cnt=0;
            while(!q.empty()){
                auto [x,y]=q.front(); q.pop(); cnt++;
                minR=min(minR,x); maxR=max(maxR,x);
                minC=min(minC,y); maxC=max(maxC,y);
                for(int k=0;k<4;k++){
                    int nx=x+dx[k], ny=y+dy[k];
                    if(nx<0||ny<0||nx>=R||ny>=C||vis[nx][ny]||g[nx][ny]!='#')continue;
                    vis[nx][ny]=1; q.push({nx,ny});
                }
            }
            if(cnt != (maxR-minR+1)*(maxC-minC+1)){
                printf("Bad placement.\n");
                return 0;
            }
            ships++;
        }
    }
    printf("There are %d ships.\n", ships);
    return 0;
}
