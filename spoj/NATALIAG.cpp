#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int M,N; scanf("%d %d",&M,&N);
        vector<string> g(M);
        for(int i=0;i<M;i++){ char buf[205]; scanf("%s",buf); g[i]=buf; }
        int sr=-1,sc=-1,tr=-1,tc=-1;
        for(int i=0;i<M;i++) for(int j=0;j<N;j++){
            if(g[i][j]=='$'){ sr=i; sc=j; }
            else if(g[i][j]=='#'){ tr=i; tc=j; }
        }
        vector<vector<int>> dist(M, vector<int>(N,-1));
        queue<pair<int,int>> q;
        dist[sr][sc]=0; q.push({sr,sc});
        int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
        while(!q.empty()){
            int x=q.front().first, y=q.front().second; q.pop();
            for(int d=0;d<4;d++){
                int nx=x+dx[d], ny=y+dy[d];
                if(nx<0||nx>=M||ny<0||ny>=N) continue;
                if(g[nx][ny]=='*' || dist[nx][ny]!=-1) continue;
                dist[nx][ny]=dist[x][y]+1;
                q.push({nx,ny});
            }
        }
        printf("%d\n", dist[tr][tc]);
    }
    return 0;
}
