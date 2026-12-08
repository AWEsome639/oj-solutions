#include <cstdio>
#include <vector>
#include <string>
#include <queue>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<string> g(n);
    char buf[2000];
    for(int i=0;i<n;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
    vector<vector<int>> d(n, vector<int>(m, -1));
    queue<pair<int,int>> q;
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) if(g[i][j]=='1'){ d[i][j]=0; q.push({i,j}); }
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    while(!q.empty()){
        auto [x,y]=q.front(); q.pop();
        for(int k=0;k<4;k++){
            int nx=x+dx[k], ny=y+dy[k];
            if(nx<0||ny<0||nx>=n||ny>=m||d[nx][ny]>=0) continue;
            d[nx][ny]=d[x][y]+1;
            q.push({nx,ny});
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++) printf("%d%c", d[i][j], j==m-1?'\n':' ');
    }
    return 0;
}
