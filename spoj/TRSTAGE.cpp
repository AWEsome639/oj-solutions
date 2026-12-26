#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m,p,a,b;
    while(scanf("%d %d %d %d %d",&n,&m,&p,&a,&b)==5){
        if(n==0&&m==0&&p==0&&a==0&&b==0) break;
        vector<double> t(n);
        for(int i=0;i<n;i++){ int x; scanf("%d",&x); t[i]=x; }
        vector<vector<pair<int,int>>> adj(m);
        for(int i=0;i<p;i++){
            int x,y,z; scanf("%d %d %d",&x,&y,&z);
            x--; y--;
            adj[x].push_back({y,z});
            adj[y].push_back({x,z});
        }
        a--; b--;
        int masks=1<<n;
        vector<vector<double>> dist(masks, vector<double>(m, 1e100));
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
        dist[0][a]=0.0;
        pq.push({0.0, 0*m+a});
        double ans=1e100;
        while(!pq.empty()){
            auto pr=pq.top(); pq.pop();
            double d=pr.first;
            int state=pr.second;
            int mask=state/m, u=state%m;
            if(d > dist[mask][u] + 1e-12) continue;
            if(u==b){ ans=d; break; }
            for(int i=0;i<n;i++) if(!(mask&(1<<i))){
                int nmask=mask|(1<<i);
                for(auto &e: adj[u]){
                    int v=e.first; double w=e.second / t[i];
                    double nd=d+w;
                    if(nd < dist[nmask][v] - 1e-12){
                        dist[nmask][v]=nd;
                        pq.push({nd, nmask*m+v});
                    }
                }
            }
        }
        if(ans>5e99) printf("Impossible\n");
        else printf("%.3f\n", ans);
    }
    return 0;
}
