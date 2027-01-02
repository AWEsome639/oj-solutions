#include <bits/stdc++.h>
using namespace std;
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    vector<vector<int>> g(N+1);
    for(int i=0;i<N-1;i++){int a,b;cin>>a>>b;g[a].push_back(b);g[b].push_back(a);}
    auto bfs=[&](int src){
        vector<int> d(N+1,-1); d[src]=0; queue<int> q; q.push(src);
        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u]) if(d[v]<0){d[v]=d[u]+1;q.push(v);}}
        int best=src;
        for(int v=1;v<=N;v++) if(d[v]>d[best]) best=v;
        return pair<int,int>(best,d[best]);
    };
    int u=bfs(1).first;
    auto r=bfs(u);
    cout<<u<<" "<<r.first<<endl;
    return 0;
}
