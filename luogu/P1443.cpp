#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n,m,x,y;
    if(scanf("%d %d %d %d",&n,&m,&x,&y)!=4)return 0;
    vector<vector<int>> d(n+1, vector<int>(m+1,-1));
    queue<pair<int,int>> q;
    d[x][y]=0; q.push({x,y});
    const int dx[8]={-2,-2,-1,-1,1,1,2,2};
    const int dy[8]={-1,1,-2,2,-2,2,-1,1};
    while(!q.empty()){
        auto [cx,cy]=q.front(); q.pop();
        for(int k=0;k<8;k++){
            int nx=cx+dx[k], ny=cy+dy[k];
            if(nx<1||nx>n||ny<1||ny>m||d[nx][ny]!=-1) continue;
            d[nx][ny]=d[cx][cy]+1;
            q.push({nx,ny});
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++) printf("%d%c", d[i][j], j==m?'\n':' ');
    }
    return 0;
}
