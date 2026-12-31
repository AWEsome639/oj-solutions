#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M; scanf("%d %d",&N,&M);
        vector<vector<int>> g(N);
        for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);--a;--b;g[a].push_back(b);g[b].push_back(a);}
        vector<int> par(N,-1), dep(N,-1);
        vector<int> st; st.push_back(0); dep[0]=0;
        int su=-1,sv=-1;
        while(!st.empty() && su==-1){
            int u=st.back(); st.pop_back();
            for(int v: g[u]){
                if(dep[v]==-1){ dep[v]=dep[u]+1; par[v]=u; st.push_back(v); }
                else if(v!=par[u]){
                    if(((dep[u]-dep[v])%2+2)%2==0 && dep[u]>=dep[v]){ su=u; sv=v; break; }
                }
            }
        }
        if(su==-1){ printf("-1\n"); continue; }
        vector<int> pu,pv; int a=su,b=sv;
        while(dep[a]>dep[b]){ pu.push_back(a); a=par[a]; }
        while(dep[b]>dep[a]){ pv.push_back(b); b=par[b]; }
        while(a!=b){ pu.push_back(a); pv.push_back(b); a=par[a]; b=par[b]; }
        pu.push_back(a);
        vector<int> cyc=pu;
        for(int i=(int)pv.size()-1;i>=0;i--) cyc.push_back(pv[i]);
        printf("%d\n",(int)cyc.size());
        for(size_t i=0;i<cyc.size();i++) printf("%d%c",cyc[i]+1,(i+1==cyc.size())?'\n':' ');
    }
    return 0;
}
