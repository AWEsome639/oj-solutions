#include <bits/stdc++.h>
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<std::vector<int>> g(N+1);
    for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
    std::vector<long long> c(N);
    for(int i=0;i<N;i++) scanf("%lld",&c[i]);
    std::sort(c.begin(),c.end());
    long long score=0;
    for(int i=0;i<N-1;i++) score+=c[i];
    printf("%lld\n",score);
    std::vector<int> order; order.reserve(N);
    std::vector<char> vis(N+1,0);
    std::queue<int> q; q.push(1); vis[1]=1;
    while(!q.empty()){int u=q.front();q.pop();order.push_back(u);for(size_t k=0;k<g[u].size();k++){int v=g[u][k];if(!vis[v]){vis[v]=1;q.push(v);}}}
    std::vector<long long> d(N+1,0);
    for(int i=0;i<N;i++) d[order[i]]=c[N-1-i];
    for(int i=1;i<=N;i++) printf("%lld%c",d[i],i==N?'\n':' ');
    return 0;
}
