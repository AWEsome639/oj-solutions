#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int VMAX=676;
    vector<int> best(VMAX*VMAX, -1);
    string s;
    while(cin>>s){
        if(s=="0") break;
        int n=stoi(s);
        vector<int> touched;
        for(int i=0;i<n;i++){
            string w; cin>>w;
            int len=w.size();
            if(len<2) continue;
            int u=(w[0]-'a')*26+(w[1]-'a');
            int v=(w[len-2]-'a')*26+(w[len-1]-'a');
            int idx=u*VMAX+v;
            if(best[idx]<0) touched.push_back(idx);
            if(len>best[idx]) best[idx]=len;
        }
        vector<int> active(VMAX,0);
        for(int idx: touched){ int u=idx/VMAX,v=idx%VMAX; active[u]=active[v]=1; }
        vector<int> mp(VMAX,-1); int V=0;
        for(int i=0;i<VMAX;i++) if(active[i]) mp[i]=V++;
        struct Edge{int u,v,w;};
        vector<Edge> edges; edges.reserve(touched.size());
        vector<vector<int>> adj(V);
        vector<int> indeg(V,0);
        for(int idx: touched){
            int u=mp[idx/VMAX], v=mp[idx%VMAX], w=best[idx];
            edges.push_back({u,v,w});
            adj[u].push_back(v); indeg[v]++;
            best[idx]=-1;
        }
        // cycle detection via Kahn
        queue<int> q; vector<int> deg=indeg;
        for(int i=0;i<V;i++) if(deg[i]==0) q.push(i);
        int seen=0;
        while(!q.empty()){ int u=q.front();q.pop();seen++; for(int v:adj[u]) if(--deg[v]==0) q.push(v); }
        if(seen==V){ cout<<"No solution.\n"; continue; }
        // Karp maximum cycle mean
        const int NEG=-1000000000;
        vector<vector<int>> F(V+1, vector<int>(V, NEG));
        for(int v=0;v<V;v++) F[0][v]=0;
        for(int k=1;k<=V;k++){
            for(auto& e: edges){
                if(F[k-1][e.u]!=NEG){
                    int val=F[k-1][e.u]+e.w;
                    if(val>F[k][e.v]) F[k][e.v]=val;
                }
            }
        }
        long double ans=-1e100L;
        for(int v=0;v<V;v++){
            if(F[V][v]==NEG) continue;
            long double mn=1e100L;
            bool any=false;
            for(int k=0;k<V;k++){
                if(F[k][v]==NEG) continue;
                long double val=(long double)(F[V][v]-F[k][v])/(V-k);
                if(val<mn) mn=val;
                any=true;
            }
            if(any && mn>ans) ans=mn;
        }
        if(ans<-1e90L){ cout<<"No solution.\n"; continue; }
        cout<<fixed<<setprecision(2)<<(double)ans<<"\n";
    }
    return 0;
}
