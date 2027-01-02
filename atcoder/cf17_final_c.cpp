#include <bits/stdc++.h>
using namespace std;
struct Sat {
    int n; vector<vector<int>> g, gr;
    Sat(int n):n(n),g(2*n),gr(2*n){}
    void imp(int a,int b){ g[a].push_back(b); gr[b].push_back(a); }
    void forbid(int i,int a,int j,int b){ imp(2*i+a,2*j+(1-b)); imp(2*j+b,2*i+(1-a)); }
    void unit(int i,int v){ imp(2*i+(1-v),2*i+v); }
    bool solve(){
        vector<int> ord, comp(2*n,-1); vector<int> vis(2*n,0);
        for(int s=0;s<2*n;s++){
            if(vis[s]) continue;
            vector<pair<int,int>> st; st.push_back({s,0}); vis[s]=1;
            while(!st.empty()){
                int v=st.back().first; int &idx=st.back().second;
                if(idx<(int)g[v].size()){
                    int to=g[v][idx++];
                    if(!vis[to]){ vis[to]=1; st.push_back({to,0}); }
                } else { ord.push_back(v); st.pop_back(); }
            }
        }
        for(int k=2*n-1;k>=0;k--){
            int s=ord[k]; if(comp[s]!=-1) continue;
            vector<int> st{s}; comp[s]=s;
            while(!st.empty()){
                int v=st.back(); st.pop_back();
                for(int to:gr[v]) if(comp[to]==-1){ comp[to]=s; st.push_back(to); }
            }
        }
        for(int i=0;i<n;i++) if(comp[2*i]==comp[2*i+1]) return false;
        return true;
    }
};
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> D(N);
    for(int i=0;i<N;i++) scanf("%d",&D[i]);
    for(int s=12;s>=1;s--){
        bool ok=true;
        for(int i=0;i<N;i++) if(D[i]<s) ok=false;
        if(!ok) continue;
        Sat sat(N);
        for(int i=0;i<N;i++){
            int p0=D[i], p1=(24-D[i])%24;
            if(p0==p1) sat.unit(i,0);
        }
        for(int i=0;i<N&&ok;i++) for(int j=i+1;j<N&&ok;j++){
            int op[2][2];
            op[0][0]=D[i]; op[0][1]=(24-D[i])%24;
            op[1][0]=D[j]; op[1][1]=(24-D[j])%24;
            for(int a=0;a<2;a++) for(int b=0;b<2;b++){
                int d=abs(op[0][a]-op[1][b]); d=min(d,24-d);
                if(d<s) sat.forbid(i,a,j,b);
            }
        }
        if(sat.solve()){ printf("%d\n",s); return 0; }
    }
    printf("0\n");
    return 0;
}
