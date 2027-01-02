#include <bits/stdc++.h>
int main(){
    int H,W; long long T;
    if(scanf("%d %d %lld",&H,&W,&T)!=3) return 0;
    static char buf[400];
    std::vector<std::string> g(H);
    for(int i=0;i<H;i++){ scanf("%s",buf); g[i]=std::string(buf); }
    int S=-1,Gp=-1;
    std::vector<int> cand;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        char ch=g[i][j];
        if(ch=='S') S=i*W+j;
        else if(ch=='G') Gp=i*W+j;
        else if(ch=='o') cand.push_back(i*W+j);
    }
    int m=(int)cand.size();
    int n=m+2;
    std::vector<int> nodes; nodes.push_back(S);
    for(int i=0;i<m;i++) nodes.push_back(cand[i]);
    nodes.push_back(Gp);
    const int INF=1000000000;
    std::vector<std::vector<int>> d(n, std::vector<int>(n, INF));
    std::vector<int> dist(H*W);
    int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
    for(int s=0;s<n;s++){
        std::fill(dist.begin(),dist.end(),-1);
        std::queue<int> q; dist[nodes[s]]=0; q.push(nodes[s]);
        while(!q.empty()){
            int u=q.front(); q.pop();
            int x=u/W, y=u%W;
            for(int k=0;k<4;k++){
                int nx=x+dx[k], ny=y+dy[k];
                if(nx<0||nx>=H||ny<0||ny>=W) continue;
                if(g[nx][ny]=='#') continue;
                int v=nx*W+ny;
                if(dist[v]!=-1) continue;
                dist[v]=dist[u]+1; q.push(v);
            }
        }
        for(int t=0;t<n;t++) if(dist[nodes[t]]>=0) d[s][t]=dist[nodes[t]];
    }
    if(d[0][n-1]==INF){ printf("-1\n"); return 0; }
    if(m==0){ printf("%d\n", (long long)d[0][n-1]<=T?0:-1); return 0; }
    std::vector<std::vector<int>> dp(1<<m, std::vector<int>(m, INF));
    for(int i=0;i<m;i++) dp[1<<i][i]=d[0][i+1];
    int best = ((long long)d[0][n-1]<=T) ? 0 : -1;
    for(int mask=0; mask<(1<<m); mask++){
        int pc=0; for(int b=0;b<m;b++) if(mask>>b&1) pc++;
        for(int i=0;i<m;i++){
            if(!(mask>>i&1)) continue;
            int cur=dp[mask][i];
            if(cur==INF) continue;
            if(d[i+1][n-1]!=INF && (long long)cur+d[i+1][n-1]<=T){ if(pc>best) best=pc; }
            for(int j=0;j<m;j++){
                if(mask>>j&1) continue;
                if(d[i+1][j+1]==INF) continue;
                int nd=cur+d[i+1][j+1];
                if(nd<dp[mask|1<<j][j]) dp[mask|1<<j][j]=nd;
            }
        }
    }
    printf("%d\n",best);
    return 0;
}
