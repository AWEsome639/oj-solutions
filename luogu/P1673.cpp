#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2)return 0;
    vector<vector<int>> g(K+1);
    for(int i=0;i<N;i++){
        int a,b; if(scanf("%d %d",&a,&b)!=2) return 0;
        if(a>=1&&a<=K&&b>=1&&b<=K) g[a].push_back(b);
    }
    vector<int> dist(K+1,-1);
    queue<int> q;
    dist[1]=0; q.push(1);
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(u==K) break;
        for(int v:g[u]) if(dist[v]<0){ dist[v]=dist[u]+1; q.push(v); }
    }
    if(dist[K]<0) printf("-1\n");
    else printf("%d\n", dist[K]+1);
    return 0;
}
