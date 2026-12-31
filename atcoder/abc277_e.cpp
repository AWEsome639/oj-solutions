#include <cstdio>
#include <vector>
#include <deque>
using namespace std;
int main(){
    int n,m,k; scanf("%d %d %d",&n,&m,&k);
    vector<vector<pair<int,int>>> g(n+1);
    for(int i=0;i<m;i++){
        int u,v,a; scanf("%d %d %d",&u,&v,&a);
        g[u].push_back({v,a}); g[v].push_back({u,a});
    }
    vector<char> sw(n+1,0);
    for(int i=0;i<k;i++){ int s; scanf("%d",&s); sw[s]=1; }
    const int INF=1<<30;
    vector<vector<int>> dist(n+1, vector<int>(2, INF));
    deque<pair<int,int>> dq;
    dist[1][1]=0; dq.push_back({1,1});
    while(!dq.empty()){
        auto cur=dq.front(); dq.pop_front();
        int v=cur.first, st=cur.second, d=dist[v][st];
        for(size_t i=0;i<g[v].size();i++){
            int u=g[v][i].first, a=g[v][i].second;
            if(a==st && dist[u][st]>d+1){ dist[u][st]=d+1; dq.push_back({u,st}); }
        }
        if(sw[v] && dist[v][1-st]>d){ dist[v][1-st]=d; dq.push_front({v,1-st}); }
    }
    int ans=dist[n][0]<dist[n][1]?dist[n][0]:dist[n][1];
    printf("%d\n", ans>=INF?-1:ans);
    return 0;
}
