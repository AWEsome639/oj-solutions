#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n,m,a,b;
    if(scanf("%d %d %d %d",&n,&m,&a,&b)!=4)return 0;
    vector<vector<int>> d(n+1, vector<int>(m+1, -1));
    queue<pair<int,int>> q;
    for(int i=0;i<a;i++){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;
        d[x][y]=0; q.push({x,y});
    }
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    while(!q.empty()){
        auto [x,y]=q.front(); q.pop();
        for(int k=0;k<4;k++){
            int nx=x+dx[k], ny=y+dy[k];
            if(nx<1||ny<1||nx>n||ny>m||d[nx][ny]>=0)continue;
            d[nx][ny]=d[x][y]+1;
            q.push({nx,ny});
        }
    }
    for(int i=0;i<b;i++){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;
        printf("%d\n", d[x][y]);
    }
    return 0;
}
