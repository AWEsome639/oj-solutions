#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<vector<char>> g(n, vector<char>(m,0));
    char buf[128];
    for(int i=0;i<n;i++){
        if(scanf("%s",buf)!=1) return 0;
        for(int j=0;j<m;j++) g[i][j]=buf[j];
    }
    int cnt=0;
    const int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){
        if(g[i][j]=='0'||g[i][j]=='#') continue;
        cnt++;
        queue<pair<int,int>> q; q.push({i,j}); g[i][j]='#';
        while(!q.empty()){
            auto [x,y]=q.front(); q.pop();
            for(int k=0;k<4;k++){
                int nx=x+dx[k], ny=y+dy[k];
                if(nx<0||nx>=n||ny<0||ny>=m) continue;
                if(g[nx][ny]=='0'||g[nx][ny]=='#') continue;
                g[nx][ny]='#'; q.push({nx,ny});
            }
        }
    }
    printf("%d\n", cnt);
    return 0;
}
