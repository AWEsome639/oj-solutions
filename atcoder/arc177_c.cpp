#include <bits/stdc++.h>
using namespace std;
int N;
vector<string> g;
long long bfs(int sr,int sc,int tr,int tc,char good){
    const long long INF = (long long)1e18;
    vector<long long> dist((size_t)N*N, INF);
    deque<int> dq;
    dist[(size_t)sr*N+sc]=0;
    dq.push_back(sr*N+sc);
    int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    while(!dq.empty()){
        int cur=dq.front(); dq.pop_front();
        int r=cur/N, cc=cur%N;
        long long d=dist[cur];
        for(int k=0;k<4;k++){
            int nr=r+dr[k], nc=cc+dc[k];
            if(nr<0||nr>=N||nc<0||nc>=N) continue;
            long long w = (g[nr][nc]==good)?0:1;
            long long nd=d+w;
            int ni=nr*N+nc;
            if(nd<dist[ni]){ dist[ni]=nd; if(w==0) dq.push_front(ni); else dq.push_back(ni); }
        }
    }
    return dist[(size_t)tr*N+tc];
}
int main(){
    if(scanf("%d",&N)!=1) return 0;
    g.resize(N);
    char buf[1000];
    for(int i=0;i<N;i++){ scanf("%s",buf); g[i]=buf; }
    long long a = bfs(0,0,N-1,N-1,'R');
    long long b = bfs(0,N-1,N-1,0,'B');
    printf("%lld\n", a+b);
    return 0;
}
