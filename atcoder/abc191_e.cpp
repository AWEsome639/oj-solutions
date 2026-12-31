#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<vector<pair<int,long long>>> g(n+1);
    vector<pair<int,long long>> out[2005];
    for(int i=0;i<m;i++){
        int a,b; long long c; scanf("%d %d %lld",&a,&b,&c);
        g[b].push_back({a,c});          /* reversed graph */
        out[a].push_back({b,c});
    }
    const long long INF=1LL<<60;
    for(int s=1;s<=n;s++){
        vector<long long> d(n+1,INF);
        priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>> pq;
        d[s]=0; pq.push({0,s});
        while(!pq.empty()){
            auto [dd,v]=pq.top(); pq.pop();
            if(dd!=d[v]) continue;
            for(auto [to,w]: g[v]) if(dd+w<d[to]){ d[to]=dd+w; pq.push({d[to],to}); }
        }
        long long ans=INF;
        for(auto [to,w]: out[s]) if(d[to]<INF) ans=min(ans,w+d[to]);
        printf("%lld\n", ans>=INF? -1 : ans);
    }
    return 0;
}
