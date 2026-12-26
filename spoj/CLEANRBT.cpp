#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int w,h;
    while(cin>>w>>h && (w||h)){
        vector<string> g(h);
        for(int i=0;i<h;i++) cin>>g[i];
        int sr=-1,sc=-1;
        vector<pair<int,int>> dirt;
        for(int i=0;i<h;i++) for(int j=0;j<w;j++){
            if(g[i][j]=='o'){ sr=i; sc=j; }
            else if(g[i][j]=='*') dirt.push_back({i,j});
        }
        int K=dirt.size();
        if(K==0){ cout<<0<<"\n"; continue; }
        vector<pair<int,int>> pts;
        pts.push_back({sr,sc});
        for(auto &p: dirt) pts.push_back(p);
        int P=K+1;
        const int INF=1e9;
        vector<vector<int>> pd(P, vector<int>(P,-1));
        int dr[4]={1,-1,0,0}, dc[4]={0,0,1,-1};
        for(int s=0;s<P;s++){
            vector<vector<int>> dist(h, vector<int>(w,-1));
            queue<pair<int,int>> q;
            dist[pts[s].first][pts[s].second]=0;
            q.push(pts[s]);
            while(!q.empty()){
                auto [r,c]=q.front(); q.pop();
                for(int k=0;k<4;k++){
                    int nr=r+dr[k], nc=c+dc[k];
                    if(nr<0||nr>=h||nc<0||nc>=w) continue;
                    if(g[nr][nc]=='x'||dist[nr][nc]!=-1) continue;
                    dist[nr][nc]=dist[r][c]+1;
                    q.push({nr,nc});
                }
            }
            for(int t=0;t<P;t++) pd[s][t]=dist[pts[t].first][pts[t].second];
        }
        bool ok=true;
        for(int i=0;i<K;i++) if(pd[0][i+1]<0){ ok=false; break; }
        if(!ok){ cout<<-1<<"\n"; continue; }
        vector<vector<int>> dp(1<<K, vector<int>(K, INF));
        for(int i=0;i<K;i++) dp[1<<i][i]=pd[0][i+1];
        for(int mask=1; mask<(1<<K); mask++){
            for(int i=0;i<K;i++){
                if(!(mask&(1<<i))) continue;
                int cur=dp[mask][i];
                if(cur>=INF) continue;
                for(int j=0;j<K;j++){
                    if(mask&(1<<j)) continue;
                    int nd=pd[i+1][j+1];
                    if(nd<0) continue;
                    int nm=mask|(1<<j);
                    if(cur+nd<dp[nm][j]) dp[nm][j]=cur+nd;
                }
            }
        }
        int ans=INF;
        int full=(1<<K)-1;
        for(int i=0;i<K;i++) ans=min(ans, dp[full][i]);
        cout << (ans>=INF? -1 : ans) << '\n';
    }
    return 0;
}
