#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n): n(n), g(n), level(n), it(n) {}
    void addEdge(int u,int v,int c){
        Edge a{v,(int)g[v].size(),c};
        Edge b{u,(int)g[u].size(),0};
        g[u].push_back(a); g[v].push_back(b);
    }
    bool bfs(int s,int t){
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s]=0; q.push(s);
        while(!q.empty()){
            int u=q.front(); q.pop();
            for(auto &e: g[u]) if(e.cap>0 && level[e.to]<0){ level[e.to]=level[u]+1; q.push(e.to); }
        }
        return level[t]>=0;
    }
    int dfs(int u,int t,int f){
        if(u==t) return f;
        for(int &i=it[u]; i<(int)g[u].size(); i++){
            Edge &e=g[u][i];
            if(e.cap>0 && level[e.to]==level[u]+1){
                int ret=dfs(e.to,t,min(f,e.cap));
                if(ret>0){ e.cap-=ret; g[e.to][e.rev].cap+=ret; return ret; }
            }
        }
        return 0;
    }
    int maxflow(int s,int t){
        int flow=0;
        while(bfs(s,t)){
            fill(it.begin(), it.end(), 0);
            while(int f=dfs(s,t,INT_MAX)) flow+=f;
        }
        return flow;
    }
};
int main(){
    // read all input, extract non-negative integers
    string data((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    vector<int> nums;
    for(size_t i=0;i<data.size();){
        if(isdigit((unsigned char)data[i])){
            int v=0;
            while(i<data.size() && isdigit((unsigned char)data[i])){ v=v*10+(data[i]-'0'); i++; }
            nums.push_back(v);
        } else i++;
    }
    if(nums.empty()) return 0;
    size_t idx=0;
    int T=nums[idx++];
    for(int tc=0; tc<T; tc++){
        int n=nums[idx++], m=nums[idx++];
        vector<pair<int,int>> edges(m);
        vector<vector<bool>> adj(n, vector<bool>(n,false));
        for(int i=0;i<m;i++){
            int u=nums[idx++], v=nums[idx++];
            edges[i]={u,v};
            if(u<n&&v<n){ adj[u][v]=adj[v][u]=true; }
        }
        if(n==0){ printf("0\n"); continue; }
        if(n==1){ printf("1\n"); continue; }
        const int INF=1000000;
        int best=INT_MAX;
        bool anyNonAdj=false;
        for(int s=0;s<n;s++){
            for(int t=s+1;t<n;t++){
                if(adj[s][t]) continue;
                anyNonAdj=true;
                Dinic din(2*n);
                for(int v=0;v<n;v++) din.addEdge(v, v+n, 1);
                for(auto &e: edges){
                    int u=e.first, v=e.second;
                    din.addEdge(u+n, v, INF);
                    din.addEdge(v+n, u, INF);
                }
                int f=din.maxflow(s+n, t);
                if(f<best) best=f;
            }
        }
        if(!anyNonAdj) best=n;
        printf("%d\n", best);
    }
    return 0;
}
