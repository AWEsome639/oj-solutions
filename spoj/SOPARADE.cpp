#include <bits/stdc++.h>
using namespace std;

struct TwoSAT {
    int n;
    vector<vector<int>> g, rg;
    TwoSAT(int n): n(n), g(2*n), rg(2*n) {}
    void addImp(int u,int v){ g[u].push_back(v); rg[v].push_back(u); }
    void addOr(int a,int b){ addImp(a^1,b); addImp(b^1,a); }
    bool satisfiable(){
        int N=2*n;
        vector<char> vis(N,0);
        vector<int> order; order.reserve(N);
        for(int s=0;s<N;s++) if(!vis[s]){
            vector<pair<int,int>> st; st.reserve(64);
            st.push_back({s,0}); vis[s]=1;
            while(!st.empty()){
                int v=st.back().first;
                int &idx=st.back().second;
                if(idx<(int)g[v].size()){
                    int to=g[v][idx++];
                    if(!vis[to]){ vis[to]=1; st.push_back({to,0}); }
                } else {
                    order.push_back(v); st.pop_back();
                }
            }
        }
        vector<int> comp(N,-1);
        int cc=0;
        vector<int> st2;
        for(int ii=N-1; ii>=0; --ii){
            int v=order[ii];
            if(comp[v]!=-1) continue;
            st2.clear(); st2.push_back(v); comp[v]=cc;
            while(!st2.empty()){
                int x=st2.back(); st2.pop_back();
                for(int to:rg[x]) if(comp[to]==-1){ comp[to]=cc; st2.push_back(to); }
            }
            cc++;
        }
        for(int i=0;i<n;i++) if(comp[2*i]==comp[2*i+1]) return false;
        return true;
    }
};

struct Rule { int b; int a[4]; };

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n,p;
        cin>>n>>p;
        vector<Rule> rules;
        rules.reserve(p);
        bool bad=false;
        for(int i=0;i<p;i++){
            int b; cin>>b;
            if(b>4){
                bad=true;
                for(int j=0;j<b;j++){ int x; cin>>x; }
            } else {
                Rule r; r.b=b;
                for(int j=0;j<b;j++) cin>>r.a[j];
                for(int x=0;x<b;x++) for(int y=x+1;y<b;y++)
                    if(r.a[x]==r.a[y]) bad=true;
                rules.push_back(r);
            }
        }
        if(bad){ cout<<"rejected\n"; continue; }
        bool any=false;
        for(int parity=0; parity<2 && !any; parity++){
            TwoSAT ts(n);
            auto isLow=[&](int pos){ return (pos%2)==parity; };
            // low rank in {1,2}, high in {3,4}; forbidden low=2 & high=3
            for(int i=1;i<n;i++){
                int p1=i, p2=i+1;
                int lowPos, highPos;
                if(isLow(p1)){ lowPos=p1; highPos=p2; }
                else { lowPos=p2; highPos=p1; }
                int lv=lowPos-1, hv=highPos-1;
                ts.addOr(2*lv, 2*hv+1); // low false OR high true
            }
            bool ok=true;
            for(const auto &r:rules){
                int L[2],H[2],lc=0,hc=0;
                for(int j=0;j<r.b;j++){
                    int pos=r.a[j];
                    if(isLow(pos)){
                        if(lc<2) L[lc]=pos-1;
                        lc++;
                    } else {
                        if(hc<2) H[hc]=pos-1;
                        hc++;
                    }
                }
                if(lc>2 || hc>2){ ok=false; break; }
                if(lc==2){
                    int a=L[0], b=L[1];
                    ts.addOr(2*a+1, 2*b+1);
                    ts.addOr(2*a, 2*b);
                }
                if(hc==2){
                    int a=H[0], b=H[1];
                    ts.addOr(2*a+1, 2*b+1);
                    ts.addOr(2*a, 2*b);
                }
            }
            if(ok && ts.satisfiable()) any=true;
        }
        cout<<(any?"approved":"rejected")<<"\n";
    }
    return 0;
}
