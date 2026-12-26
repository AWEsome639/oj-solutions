#include <bits/stdc++.h>
using namespace std;
int main(){
    int W,H;
    if(scanf("%d %d",&W,&H)!=2) return 0;
    vector<string> g(H);
    for(int i=0;i<H;i++){ char buf[205]; scanf("%s",buf); g[i]=buf; }
    int sr=-1,sc=-1,tr=-1,tc=-1;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        if(g[i][j]=='C'){
            if(sr==-1){ sr=i; sc=j; } else { tr=i; tc=j; }
        }
    }
    int dr[4]={0,1,0,-1};
    int dc[4]={1,0,-1,0};
    const int INF=1e9;
    vector<vector<array<int,4>>> dist(H, vector<array<int,4>>(W));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) for(int d=0;d<4;d++) dist[i][j][d]=INF;
    deque<array<int,3>> dq;
    for(int d=0;d<4;d++){
        dist[sr][sc][d]=0;
        dq.push_back({sr,sc,d});
    }
    while(!dq.empty()){
        auto st=dq.front(); dq.pop_front();
        int r=st[0], c=st[1], d=st[2];
        int cur=dist[r][c][d];
        if(r==tr && c==tc){ printf("%d\n", cur); return 0; }
        // straight
        int nr=r+dr[d], nc=c+dc[d];
        if(nr>=0&&nr<H&&nc>=0&&nc<W&&g[nr][nc]!='*'){
            if(cur < dist[nr][nc][d]){
                dist[nr][nc][d]=cur;
                dq.push_front({nr,nc,d});
            }
        }
        // turn left/right
        for(int nd: {(d+1)%4, (d+3)%4}){
            if(cur+1 < dist[r][c][nd]){
                dist[r][c][nd]=cur+1;
                dq.push_back({r,c,nd});
            }
        }
    }
    return 0;
}
