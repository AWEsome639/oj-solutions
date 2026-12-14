#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin>>N;
    vector<vector<tuple<int,long long,long long>>> g(N+1);
    vector<int> U(N),V(N);
    vector<long long> C1(N),C2(N);
    for(int i=0;i<N-1;i++){
        int a,b; long long c1,c2; cin>>a>>b>>c1>>c2;
        U[i]=a;V[i]=b;C1[i]=c1;C2[i]=c2;
        g[a].push_back(make_tuple(b,c1,c2));
        g[b].push_back(make_tuple(a,c1,c2));
    }
    int LOG=1; while((1<<LOG)<=N) LOG++;
    vector<vector<int>> par(LOG, vector<int>(N+1,0));
    vector<int> dep(N+1,0);
    vector<int> order; order.reserve(N);
    stack<int> st; st.push(1); par[0][1]=0; dep[1]=0;
    vector<bool> vis(N+1,false); vis[1]=true;
    while(!st.empty()){
        int v=st.top(); st.pop(); order.push_back(v);
        for(auto &e:g[v]){
            int to=get<0>(e);
            if(!vis[to]){vis[to]=true; dep[to]=dep[v]+1; par[0][to]=v; st.push(to);}
        }
    }
    for(int k=1;k<LOG;k++) for(int v=1;v<=N;v++) par[k][v]=par[k-1][par[k-1][v]];
    auto lca=[&](int a,int b){
        if(dep[a]<dep[b]) swap(a,b);
        int d=dep[a]-dep[b];
        for(int k=0;k<LOG;k++) if(d>>k&1) a=par[k][a];
        if(a==b) return a;
        for(int k=LOG-1;k>=0;k--) if(par[k][a]!=par[k][b]){a=par[k][a];b=par[k][b];}
        return par[0][a];
    };
    vector<long long> cnt(N+1,0);
    for(int i=1;i<N;i++){
        int u=i,v=i+1;
        int w=lca(u,v);
        cnt[u]++; cnt[v]++; cnt[w]-=2;
    }
    reverse(order.begin(),order.end());
    for(int v:order) if(par[0][v]!=0) cnt[par[0][v]]+=cnt[v];
    long long ans=0;
    for(int i=0;i<N-1;i++){
        long long t = dep[U[i]]>dep[V[i]]?cnt[U[i]]:cnt[V[i]];
        ans += min(t*C1[i], C2[i]);
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(N log N), Memory: O(N log N)
