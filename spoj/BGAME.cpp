// SPOJ BGAME - Game on board
//
// Let a0,b0 be the two starts, d = dist(a0,b0) over white cells,
// al(v)=dist(v,a0), be(v)=dist(v,b0).  The grid graph is bipartite, so after s
// steps A satisfies al ≡ s (mod 2) and B satisfies al ≡ d+s (mod 2), where
// s = (turns taken) + (jumps taken) for that player.
//
// A player saves exactly one turn iff he jumps *forward* through the opponent
// (two steps towards his own goal inside one turn).  Just before B's tau-th
// turn (A has done tau turns, B tau-1) such a jump needs al(A)=al(B)-1, whose
// parity gives   jA ≡ d + jB (mod 2);  just before A's tau-th turn it needs
//   jA ≡ d+1+jB (mod 2).
// Hence with jA=jB=0 the first jump is possible only for B (d even) or only
// for A (d odd); afterwards they alternate.
//
// d odd : A walks any shortest path and never jumps -> t_A = d.  B can never
//         make a parity-legal forward jump, so t_B >= d, and A moves first:
//         A WINS.
// d=2m even : A can never jump first, and detours cost A an even number of
//         turns (they only delay, never avoid, the meeting).  If B lands one
//         forward jump then t_B = d-1 < d <= t_A and B wins; after such a jump
//         B is behind A, so A can never answer with a forward jump.  Level
//         counting shows the jump is possible only at B's turn m, with A on
//         level m and B on level m+1 of S_j = {v : al(v)=j, be(v)=d-j}.
//         The game becomes an AND-OR game on the shortest-path DAG:
//            A: a0=x0->x1->...->xm (x_i in S_i),  B: b0=y0->...->y_{m-1}
//            (y_j in S_{d-j}),  move order A1,B1,...,A_{m-1},B_{m-1},A_m, and
//            B wins  <=>  x_m ~ y_{m-1}.
//         Backward induction (u in S_{tau-1}, v in S_{d-tau+1}):
//            W_m(u)   = { v in S_{m+1} : fwd(u) ⊆ N(v) }
//            T(u')    = ⋃_{v' in W_{tau+1}(u')} fwd(v')      (⊆ S_{d-tau+1})
//            W_tau(u) = ⋂_{u' in fwd(u)} T(u')
//            B wins   <=>  b0 ∈ W_1(a0).
// Sets are bitsets: one test case costs O(4 * Σ_tau |S_{tau-1}|·|S_{d-tau}|)
// elementary bit operations plus O(Σ |S|^2/64) word operations.
#include <bits/stdc++.h>
using namespace std;

struct BS {                                   // block of row-major bitsets
    vector<unsigned long long> w;
    int rows, cols, words;
    BS():rows(0),cols(0),words(0){}
    void init(int r,int c){ rows=r; cols=c; words=(c+63)>>6; w.assign((size_t)r*words,0ULL); }
    inline void set(int r,int c){ w[(size_t)r*words+(c>>6)] |= 1ULL<<(c&63); }
    inline bool test(int r,int c) const { return ((w[(size_t)r*words+(c>>6)]>>(c&63))&1ULL)!=0; }
    inline unsigned long long* row(int r){ return &w[(size_t)r*words]; }
    bool empty() const { for(size_t i=0;i<w.size();++i) if(w[i]) return false; return true; }
    void swapWith(BS& o){ w.swap(o.w); swap(rows,o.rows); swap(cols,o.cols); swap(words,o.words); }
};

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    static char buf[512];
    while(T--){
        int n; scanf("%d",&n);
        vector<string> g(n);
        for(int i=0;i<n;i++){ scanf("%s",buf); g[i]=buf; }
        int NN=n*n;
        vector<int> id(NN,-1), cell; cell.reserve(NN);
        int A=-1,B=-1;
        for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(g[i][j]!='#'){
            int k=(int)cell.size(); cell.push_back(i*n+j); id[i*n+j]=k;
            if(g[i][j]=='A') A=k; else if(g[i][j]=='B') B=k;
        }
        int V=(int)cell.size();
        vector<array<int,4> > adj(V); vector<int> deg(V,0);
        static const int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
        for(int k=0;k<V;k++){
            int i=cell[k]/n, j=cell[k]%n;
            for(int z=0;z<4;z++){
                int x=i+dx[z], y=j+dy[z];
                if(x<0||x>=n||y<0||y>=n) continue;
                int w=id[x*n+y];
                if(w>=0) adj[k][deg[k]++]=w;
            }
        }
        vector<int> al(V,-1), be(V,-1), q(V);
        if(V>0&&A>=0){ int h=0,t=0; al[A]=0; q[t++]=A;
            while(h<t){ int u=q[h++]; for(int z=0;z<deg[u];z++){ int v=adj[u][z]; if(al[v]<0){ al[v]=al[u]+1; q[t++]=v; } } } }
        if(V>0&&B>=0){ int h=0,t=0; be[B]=0; q[t++]=B;
            while(h<t){ int u=q[h++]; for(int z=0;z<deg[u];z++){ int v=adj[u][z]; if(be[v]<0){ be[v]=be[u]+1; q[t++]=v; } } } }
        int d = (A>=0&&B>=0)? al[B] : -1;
        char ans='A';
        if(d>0 && (d&1)==0){
            int m=d/2;
            vector<vector<int> > lev(d+1);
            vector<int> lid(V,-1), lvl(V,-1);
            for(int v=0;v<V;v++) if(al[v]>=0 && be[v]>=0 && al[v]+be[v]==d){
                lvl[v]=al[v]; lid[v]=(int)lev[al[v]].size(); lev[al[v]].push_back(v);
            }
            vector<array<int,4> > fwd(V), bwd(V); vector<int> fc(V,0), bc(V,0);
            for(int v=0;v<V;v++) if(lvl[v]>=0){
                for(int z=0;z<deg[v];z++){ int w=adj[v][z]; if(lvl[w]<0) continue;
                    if(lvl[w]==lvl[v]+1) fwd[v][fc[v]++]=lid[w];
                    else if(lvl[w]==lvl[v]-1) bwd[v][bc[v]++]=lid[w];
                }
            }
            // ---- stage tau = m : rows = S_{m-1}, cols = S_{m+1} ----
            int lu=(int)lev[m-1].size(), lm=(int)lev[m].size(), lv=(int)lev[m+1].size();
            BS W; W.init(lu,lv);
            vector<int> mark(max(1,lm),0), seen(max(1,lu),0);
            int stamp=1;
            for(int vi=0; vi<lv; vi++, stamp++){
                int v=lev[m+1][vi];
                for(int z=0;z<bc[v];z++) mark[bwd[v][z]]=stamp;
                for(int z=0;z<bc[v];z++){
                    int w=lev[m][bwd[v][z]];
                    for(int y=0;y<bc[w];y++){
                        int ui=bwd[w][y];                 // local index in S_{m-1}
                        if(seen[ui]==stamp) continue;
                        seen[ui]=stamp;
                        int u=lev[m-1][ui];
                        if(fc[u]==0) continue;
                        bool ok=true;
                        for(int z2=0;z2<fc[u];z2++) if(mark[fwd[u][z2]]!=stamp){ ok=false; break; }
                        if(ok) W.set(ui,vi);
                    }
                }
            }
            // ---- backward induction tau = m-1 .. 1 ----
            for(int tau=m-1; tau>=1; tau--){
                if(W.empty()) break;
                int vl=d-tau;                              // v' level (= cols of W)
                int nl=vl+1;                               // new cols level
                int nT=(int)lev[tau].size(), nN=(int)lev[nl].size(), cuv=(int)lev[vl].size();
                BS T; T.init(nT,nN);
                int wsrc=W.words;
                for(int ui=0; ui<nT; ui++){
                    unsigned long long* r=W.row(ui);
                    unsigned long long* tr=T.row(ui);
                    for(int wi=0; wi<wsrc; wi++){
                        unsigned long long x=r[wi];
                        while(x){
                            int b=__builtin_ctzll(x); x&=x-1;
                            int vp=wi*64+b; if(vp>=cuv) break;
                            int vv=lev[vl][vp];
                            for(int z2=0;z2<fc[vv];z2++){ int c=fwd[vv][z2]; tr[c>>6] |= 1ULL<<(c&63); }
                        }
                    }
                }
                int nU=(int)lev[tau-1].size(), nw=(nN+63)>>6;
                BS W2; W2.init(nU,nN);
                for(int ui=0; ui<nU; ui++){
                    int u=lev[tau-1][ui];
                    unsigned long long* dst=W2.row(ui);
                    for(int wi=0;wi<nw;wi++) dst[wi]=~0ULL;
                    if(nN&63) dst[nw-1] &= (1ULL<<(nN&63))-1ULL;
                    for(int z2=0;z2<fc[u];z2++){
                        unsigned long long* src=T.row(fwd[u][z2]);
                        for(int wi=0;wi<nw;wi++) dst[wi]&=src[wi];
                    }
                }
                W.swapWith(W2);
            }
            bool bw = (W.rows==1 && W.cols==1 && W.test(0,0));
            ans = bw ? 'B' : 'A';
        }
        printf("%c\n",ans);
    }
    return 0;
}
