#include <bits/stdc++.h>
using namespace std;
int n, timer=0;
vector<vector<int>> g;
vector<int> par, dep, tin, tout, bit;
void dfs(){
    vector<pair<int,int>> st;
    st.push_back({1,0});
    par[1]=0; dep[1]=0;
    while(!st.empty()){
        int u=st.back().first, &stt=st.back().second;
        if(stt==0){
            tin[u]=++timer; stt=1;
            for(int v:g[u]) if(v!=par[u]){
                par[v]=u; dep[v]=dep[u]+1; st.push_back({v,0});
            }
        } else {
            tout[u]=timer; st.pop_back();
        }
    }
}
void add(int i,int v){ for(;i<=n;i+=i&-i) bit[i]+=v; }
int query(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    scanf("%d",&n);
    g.assign(n+1,{}); par.assign(n+1,0); dep.assign(n+1,0);
    tin.assign(n+1,0); tout.assign(n+1,0); bit.assign(n+2,0);
    for(int i=0;i<n-1;i++){ int a,b; scanf("%d %d",&a,&b); g[a].push_back(b); g[b].push_back(a); }
    dfs();
    int m; scanf("%d",&m);
    for(int i=0;i<n+m-1;i++){
        char op[4]; scanf("%s",op);
        if(op[0]=='W'){
            int a; scanf("%d",&a);
            printf("%d\n", dep[a]-query(tin[a]));
        } else {
            int a,b; scanf("%d %d",&a,&b);
            int c = dep[a]>dep[b]?a:b;
            add(tin[c],1); add(tout[c]+1,-1);
        }
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n)
