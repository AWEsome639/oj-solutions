#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int readInt(){
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; }
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')){ ipos++; if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; } }
    int x=0;
    while(true){
        while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
        if(ipos<ilen) break;
        ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0;
        if(ilen<=0) break;
        if(ibuf[0]<'0'||ibuf[0]>'9') break;
    }
    return x;
}
int main(){
    int T=readInt();
    string out;
    for(int tc=1;tc<=T;tc++){
        int N=readInt();
        vector<vector<pair<int,int>>> adj(N+1);
        for(int i=0;i<N-1;i++){
            int x=readInt(), y=readInt(), z=readInt();
            adj[x].push_back({y,z});
            adj[y].push_back({x,z});
        }
        vector<int> parent(N+1,0), pw(N+1,0), sz(N+1,1), order;
        order.reserve(N);
        vector<int> st;
        st.reserve(N);
        st.push_back(1);
        parent[1]=-1;
        while(!st.empty()){
            int u=st.back(); st.pop_back();
            order.push_back(u);
            for(auto &e: adj[u]){
                int v=e.first;
                if(v==parent[u]) continue;
                parent[v]=u;
                pw[v]=e.second;
                st.push_back(v);
            }
        }
        ll ans=0;
        for(int i=(int)order.size()-1;i>=0;i--){
            int u=order[i];
            if(parent[u]>0){
                int s=sz[u];
                ans += 2LL * min(s, N-s) * (ll)pw[u];
                sz[parent[u]] += s;
            }
        }
        out += "Case #"; out += to_string(tc); out += ": "; out += to_string(ans); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
