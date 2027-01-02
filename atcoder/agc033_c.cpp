#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<vector<int>> adj(N);
    for(int i=0;i<N-1;i++){ int a,b; scanf("%d %d",&a,&b); --a;--b; adj[a].push_back(b); adj[b].push_back(a); }
    auto bfs=[&](int s){
        vector<int> d(N,-1); d[s]=0; vector<int> q; q.reserve(N); q.push_back(s);
        for(size_t h=0;h<q.size();h++){ int x=q[h]; for(int y:adj[x]) if(d[y]<0){ d[y]=d[x]+1; q.push_back(y);} }
        return d;
    };
    vector<int> d0=bfs(0);
    int u=max_element(d0.begin(),d0.end())-d0.begin();
    vector<int> d1=bfs(u);
    int D=*max_element(d1.begin(),d1.end());
    printf("%s\n", (D%3!=1)?"First":"Second");
    return 0;
}
