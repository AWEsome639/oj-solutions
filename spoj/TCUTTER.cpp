#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while(cin>>N && N!=0){
        struct Cut { long long x1,y1,x2,y2; };
        vector<Cut> cuts(N);
        vector<long long> xs, ys;
        for(int i=0;i<N;i++){
            long long x1,y1,x2,y2;
            cin>>x1>>y1>>x2>>y2;
            if(x1>x2) swap(x1,x2);
            if(y1>y2) swap(y1,y2);
            cuts[i]={x1,y1,x2,y2};
            xs.push_back(x1); xs.push_back(x2);
            ys.push_back(y1); ys.push_back(y2);
        }
        sort(xs.begin(),xs.end()); xs.erase(unique(xs.begin(),xs.end()),xs.end());
        sort(ys.begin(),ys.end()); ys.erase(unique(ys.begin(),ys.end()),ys.end());
        int nx=(int)xs.size(), ny=(int)ys.size();
        // cells: x interval 0..nx (0=(-inf,xs[0]), nx=(xs.back(),inf)), y 0..ny
        int CX=nx+1, CY=ny+1;
        vector<vector<char>> vwall(nx, vector<char>(CY,0)); // vwall[ix][cy]: vertical line xs[ix] blocked for cell y interval cy
        vector<vector<char>> hwall(CX, vector<char>(ny,0)); // hwall[cx][iy]: horizontal line ys[iy] blocked for cell x interval cx
        for(auto &c:cuts){
            if(c.x1==c.x2){
                int ix=lower_bound(xs.begin(),xs.end(),c.x1)-xs.begin();
                int a=lower_bound(ys.begin(),ys.end(),c.y1)-ys.begin();
                int b=lower_bound(ys.begin(),ys.end(),c.y2)-ys.begin();
                for(int cy=a+1; cy<=b; ++cy) vwall[ix][cy]=1;
            } else {
                int iy=lower_bound(ys.begin(),ys.end(),c.y1)-ys.begin();
                int a=lower_bound(xs.begin(),xs.end(),c.x1)-xs.begin();
                int b=lower_bound(xs.begin(),xs.end(),c.x2)-xs.begin();
                for(int cx=a+1; cx<=b; ++cx) hwall[cx][iy]=1;
            }
        }
        vector<vector<char>> vis(CX, vector<char>(CY,0));
        queue<pair<int,int>> q;
        vis[0][0]=1; q.push({0,0});
        while(!q.empty()){
            auto [x,y]=q.front(); q.pop();
            if(x>0 && !vwall[x-1][y] && !vis[x-1][y]){ vis[x-1][y]=1; q.push({x-1,y}); }
            if(x+1<CX && !vwall[x][y] && !vis[x+1][y]){ vis[x+1][y]=1; q.push({x+1,y}); }
            if(y>0 && !hwall[x][y-1] && !vis[x][y-1]){ vis[x][y-1]=1; q.push({x,y-1}); }
            if(y+1<CY && !hwall[x][y] && !vis[x][y+1]){ vis[x][y+1]=1; q.push({x,y+1}); }
        }
        // count connected components of unvisited cells (ignoring cuts between them)
        int holes=0;
        for(int x=0;x<CX;x++) for(int y=0;y<CY;y++){
            if(vis[x][y]) continue;
            holes++;
            queue<pair<int,int>> qq;
            vis[x][y]=1; qq.push({x,y});
            while(!qq.empty()){
                auto [cx,cy]=qq.front(); qq.pop();
                int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
                for(int k=0;k<4;k++){
                    int nx2=cx+dx[k], ny2=cy+dy[k];
                    if(nx2<0||nx2>=CX||ny2<0||ny2>=CY) continue;
                    if(!vis[nx2][ny2]){ vis[nx2][ny2]=1; qq.push({nx2,ny2}); }
                }
            }
        }
        cout<<holes<<"\n";
    }
    return 0;
}
