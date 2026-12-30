#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
static int n,m;
static vector<int> head, nxt, to;
static vector<int> rhead, rnxt, rto;
static void addEdge(vector<int>&h, vector<int>&nx, vector<int>&t, int *cnt, int u, int v){
    t.push_back(v); nx.push_back(h[u]); h[u]=*cnt; (*cnt)++;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    vector<int> order, comp, indeg;
    vector<char> vis;
    while(T--){
        scanf("%d %d",&n,&m);
        head.assign(n,-1); nxt.clear(); to.clear();
        rhead.assign(n,-1); rnxt.clear(); rto.clear();
        for(int i=0;i<m;i++){
            int a,b; scanf("%d %d",&a,&b);
            to.push_back(b); nxt.push_back(head[a]); head[a]=(int)to.size()-1;
            rto.push_back(a); rnxt.push_back(rhead[b]); rhead[b]=(int)rto.size()-1;
        }
        /* first pass: finishing order (iterative) */
        vis.assign(n,0); order.clear(); order.reserve(n);
        vector<int> st, it;
        for(int s=0;s<n;s++){
            if(vis[s]) continue;
            st.clear(); it.clear();
            st.push_back(s); it.push_back(head[s]); vis[s]=1;
            while(!st.empty()){
                int u=st.back();
                int &e=it.back();
                if(e==-1){ order.push_back(u); st.pop_back(); it.pop_back(); continue; }
                int v=to[e]; e=nxt[e];
                if(!vis[v]){ vis[v]=1; st.push_back(v); it.push_back(head[v]); }
            }
        }
        /* second pass on reverse graph in reverse finishing order */
        comp.assign(n,-1);
        int cc=0;
        for(int k=n-1;k>=0;k--){
            int s=order[k];
            if(comp[s]!=-1) continue;
            st.clear(); st.push_back(s); comp[s]=cc;
            while(!st.empty()){
                int u=st.back(); st.pop_back();
                for(int e=rhead[u]; e!=-1; e=rnxt[e]){
                    int v=rto[e];
                    if(comp[v]==-1){ comp[v]=cc; st.push_back(v); }
                }
            }
            cc++;
        }
        indeg.assign(cc,0);
        for(int u=0;u<n;u++) for(int e=head[u]; e!=-1; e=nxt[e]){
            int v=to[e];
            if(comp[u]!=comp[v]) indeg[comp[v]]=1;
        }
        int src=-1, cntSrc=0;
        for(int c=0;c<cc;c++) if(!indeg[c]){ src=c; cntSrc++; if(cntSrc>1) break; }
        if(cntSrc==1){
            for(int v=0;v<n;v++) if(comp[v]==src) printf("%d\n", v);
        } else printf("Confused\n");
        printf("\n");
    }
    return 0;
}
