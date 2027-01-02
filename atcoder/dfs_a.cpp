#include <bits/stdc++.h>
using namespace std;
int H,W; char g[505][505]; int vis[505][505];
int main(){
    if(scanf("%d %d",&H,&W)!=2) return 0;
    for(int i=0;i<H;i++) scanf("%s",g[i]);
    int sx=-1,sy=-1;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) if(g[i][j]=='s'){ sx=i; sy=j; }
    vector<pair<int,int>> st; st.push_back({sx,sy}); vis[sx][sy]=1;
    int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
    bool ok=false;
    while(!st.empty()){
        auto [x,y]=st.back(); st.pop_back();
        if(g[x][y]=='g'){ ok=true; break; }
        for(int d=0;d<4;d++){
            int nx=x+dx[d], ny=y+dy[d];
            if(nx<0||ny<0||nx>=H||ny>=W) continue;
            if(vis[nx][ny]||g[nx][ny]=='#') continue;
            vis[nx][ny]=1; st.push_back({nx,ny});
        }
    }
    printf("%s\n", ok?"Yes":"No");
    return 0;
}
