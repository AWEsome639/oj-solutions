#include <bits/stdc++.h>
using namespace std;
int H,W;
char g[2010][2010];
int dist[2010][2010];
vector<pair<int,int>> pos[26];
int main(){
    scanf("%d %d",&H,&W);
    int si=-1,sj=-1,gi=-1,gj=-1;
    for(int i=0;i<H;i++){ scanf("%s",g[i]); for(int j=0;j<W;j++){ char c=g[i][j];
        if(c=='S'){si=i;sj=j;} else if(c=='G'){gi=i;gj=j;} else if(c>='a'&&c<='z') pos[c-'a'].push_back({i,j}); } }
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) dist[i][j]=-1;
    deque<pair<int,int>> q; dist[si][sj]=0; q.push_back({si,sj});
    int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
    while(!q.empty()){
        auto [x,y]=q.front(); q.pop_front();
        int dd=dist[x][y];
        for(int k=0;k<4;k++){ int nx=x+dx[k], ny=y+dy[k];
            if(nx<0||ny<0||nx>=H||ny>=W) continue; if(g[nx][ny]=='#') continue;
            if(dist[nx][ny]<0){ dist[nx][ny]=dd+1; q.push_back({nx,ny}); } }
        if(g[x][y]>='a'&&g[x][y]<='z'){ int c=g[x][y]-'a';
            for(auto&p:pos[c]){ if(dist[p.first][p.second]<0){ dist[p.first][p.second]=dd+1; q.push_back(p);} }
            pos[c].clear(); }
    }
    printf("%d\n",gi>=0?dist[gi][gj]:-1);
    return 0;
}
