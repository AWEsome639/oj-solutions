#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M;
    if(!(cin>>N>>M)) return 0;
    int E=2*M;
    vector<int> head(N+1,-1), to(E), wt(E), eid(E), nxt(E);
    int ec=0;
    for(int i=0;i<M;i++){
        int a,b,c; cin>>a>>b>>c;
        to[ec]=b; wt[ec]=c; eid[ec]=i; nxt[ec]=head[a]; head[a]=ec++;
        to[ec]=a; wt[ec]=c; eid[ec]=i; nxt[ec]=head[b]; head[b]=ec++;
    }
    const ll INF=(ll)4e18;
    vector<ll> dist(N+1, INF);
    vector<int> par(N+1,-1);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dist[1]=0; pq.push({0,1});
    while(!pq.empty()){
        pair<ll,int> t=pq.top(); pq.pop();
        int v=t.second;
        if(t.first!=dist[v]) continue;
        for(int e=head[v]; e!=-1; e=nxt[e]){
            int u=to[e];
            ll nd=t.first+wt[e];
            if(nd<dist[u]){ dist[u]=nd; par[u]=eid[e]; pq.push({nd,u}); }
        }
    }
    for(int v=2; v<=N; v++){ cout<<par[v]+1; cout<<(v==N?'\n':' '); }
    return 0;
}
