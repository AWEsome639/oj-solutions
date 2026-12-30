#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int x,a,b;
    if(scanf("%d %d %d",&x,&a,&b)!=3) return 0;
    vector<vector<int>> adj(x+1);
    vector<int> p(x+1,0);
    for(int i=1;i<=x;i++){ if(i==a) continue; int q; if(scanf("%d",&q)!=1) return 0; p[i]=q; adj[i].push_back(q); adj[q].push_back(i); }
    vector<int> par(x+1,0); vector<char> vis(x+1,0);
    vector<int> st; st.push_back(b); vis[b]=1; par[b]=0;
    for(size_t h=0;h<st.size();h++){ int u=st[h]; for(int v: adj[u]) if(!vis[v]){ vis[v]=1; par[v]=u; st.push_back(v);} }
    bool first=true;
    for(int i=1;i<=x;i++){ if(i==b) continue; if(!first) putchar(' '); first=false; printf("%d",par[i]); }
    printf("\n");
    return 0;
}
