#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 1;
    int ch,cw,dh,dw; scanf("%d %d %d %d",&ch,&cw,&dh,&dw);
    ch--;cw--;dh--;dw--;
    vector<string> g(H);
    for(int i=0;i<H;i++){ char s[1005]; scanf("%s",s); g[i]=s; }
    const int INF=1e9;
    vector<vector<int>> dist(H, vector<int>(W, INF));
    deque<pair<int,int>> dq;
    dist[ch][cw]=0; dq.push_back({ch,cw});
    int dx4[4]={1,-1,0,0}, dy4[4]={0,0,1,-1};
    while(!dq.empty()){
        auto [x,y]=dq.front(); dq.pop_front();
        int d=dist[x][y];
        for(int k=0;k<4;k++){
            int nx=x+dx4[k], ny=y+dy4[k];
            if(nx<0||nx>=H||ny<0||ny>=W||g[nx][ny]=='#') continue;
            if(dist[nx][ny]>d){ dist[nx][ny]=d; dq.push_front({nx,ny}); }
        }
        for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++){
            if(i==0&&j==0) continue;
            int nx=x+i, ny=y+j;
            if(nx<0||nx>=H||ny<0||ny>=W||g[nx][ny]=='#') continue;
            if(dist[nx][ny]>d+1){ dist[nx][ny]=d+1; dq.push_back({nx,ny}); }
        }
    }
    int res=dist[dh][dw];
    printf("%d\n", res>=INF?-1:res);
    return 0;
}
