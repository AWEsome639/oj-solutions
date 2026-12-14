#include <bits/stdc++.h>
using namespace std;
const int MAXN=50005;
int can[MAXN], fa[MAXN], ans[MAXN];
vector<int> g[MAXN], ch[MAXN];
bitset<MAXN> buf, son[MAXN], anc[MAXN];

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    for(int i=1;i<=n;i++) cin>>can[i];
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> order; order.reserve(n);
    queue<int> q; q.push(1); fa[1]=0;
    vector<char> vis(n+1,0); vis[1]=1;
    while(!q.empty()){
        int u=q.front(); q.pop();
        order.push_back(u);
        for(int v:g[u]) if(!vis[v]){
            vis[v]=1; fa[v]=u; ch[u].push_back(v); q.push(v);
        }
    }
    for(int idx=n-1; idx>=0; idx--){
        int u=order[idx];
        son[u][0]=can[u];
        for(int v:ch[u]) son[u] |= son[v] << 1;
    }
    anc[1][0]=can[1];
    for(int u:order){
        anc[u][0]=can[u];
        ans[u]=(son[u]|anc[u]).count();
        buf=anc[u];
        for(int c:ch[u]){
            anc[c] |= buf << 1;
            buf |= son[c] << 1;
        }
        buf=anc[u];
        for(int i=(int)ch[u].size()-1;i>=0;i--){
            int c=ch[u][i];
            anc[c] |= buf << 1;
            buf |= son[c] << 1;
        }
    }
    for(int i=1;i<=n;i++) cout<<ans[i]<<"\n";
    return 0;
}
// Time: O(n^2 / 64), Memory: O(n^2 / 8)
