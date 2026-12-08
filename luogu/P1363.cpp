#include <cstdio>
#include <vector>
#include <string>
#include <queue>
#include <cstdlib>
using namespace std;
int main(){
    int n,m;
    // 多组数据直到 EOF
    while(scanf("%d %d",&n,&m)==2){
        vector<string> g(n);
        char buf[2000];
        int sx=0,sy=0;
        for(int i=0;i<n;i++){
            if(scanf("%s",buf)!=1) return 0;
            g[i]=buf;
            for(int j=0;j<m;j++) if(g[i][j]=='S'){ sx=i; sy=j; }
        }
        // visited[i][j] 记录曾经到达该格时的「绝对坐标」；若同一格被不同绝对坐标到达 → 无限
        vector<vector<long long>> vis(n, vector<long long>(m, 0));
        // 用 0 表示未访问；否则存 (ax*n+ay) 的哈希（用 long long 存 ax*(m+1)+ay 但需可区分）
        // 更稳妥：存 ax 与 ay 分开
        vector<vector<int>> vx(n, vector<int>(m, 0)), vy(n, vector<int>(m, 0));
        vector<vector<char>> seen(n, vector<char>(m,0));
        struct Node{int x,y; int ax, ay;};
        queue<Node> q;
        q.push({sx,sy,0,0});
        seen[sx][sy]=1; vx[sx][sy]=0; vy[sx][sy]=0;
        const int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
        bool inf=false;
        while(!q.empty() && !inf){
            Node u=q.front(); q.pop();
            for(int k=0;k<4;k++){
                int nx=u.x+dx[k], ny=u.y+dy[k];
                int nax=u.ax, nay=u.ay;
                if(nx<0){ nx+=n; nax--; }
                else if(nx>=n){ nx-=n; nax++; }
                if(ny<0){ ny+=m; nay--; }
                else if(ny>=m){ ny-=m; nay++; }
                if(g[nx][ny]=='#') continue;
                if(!seen[nx][ny]){ seen[nx][ny]=1; vx[nx][ny]=nax; vy[nx][ny]=nay; q.push({nx,ny,nax,nay}); }
                else if(vx[nx][ny]!=nax || vy[nx][ny]!=nay){ inf=true; break; }
            }
        }
        printf("%s\n", inf?"Yes":"No");
    }
    return 0;
}
