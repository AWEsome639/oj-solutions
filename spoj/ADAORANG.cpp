#include <bits/stdc++.h>
using namespace std;
static inline int rd(){ int c=getchar(); while(c<'0'||c>'9'){ if(c==EOF) return -1; c=getchar(); } int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=getchar(); } return x; }
static const int W=4;
static int N;
static vector<int> head_, nxt_, to_;
static vector<int> shade_, dep_, par0;
static vector<array<unsigned long long,W>> sub_;
static vector<array<int,20>> up_;
static vector<int> order_, stk_;
static inline void addEdge(int u,int v,int &ec){ to_[ec]=v; nxt_[ec]=head_[u]; head_[u]=ec++; }
int main(){
    int T=rd(); if(T<0) return 0;
    while(T--){
        N=rd(); int Q=rd(), R=rd();
        sub_.assign(N, {});
        shade_.resize(N); dep_.assign(N,0); par0.assign(N,-1);
        int mx=1; while((1<<mx)<max(N,1)) mx++; if(mx<1) mx=1;
        up_.assign(N, {});
        for(int i=0;i<N;i++){ shade_[i]=rd(); }
        head_.assign(N,-1); nxt_.assign(2*max(N-1,0)+1,0); to_.assign(2*max(N-1,0)+1,0);
        int ec=0;
        for(int i=0;i<N-1;i++){ int a=rd(), b=rd(); addEdge(a,b,ec); addEdge(b,a,ec); }
        order_.clear(); order_.reserve(N);
        stk_.clear(); stk_.push_back(R); par0[R]=-1; dep_[R]=0;
        while(!stk_.empty()){
            int v=stk_.back(); stk_.pop_back(); order_.push_back(v);
            for(int e=head_[v]; e!=-1; e=nxt_[e]){ int u=to_[e]; if(u==par0[v]) continue; par0[u]=v; dep_[u]=dep_[v]+1; stk_.push_back(u); }
        }
        for(int i=0;i<N;i++){
            sub_[i][0]=sub_[i][1]=sub_[i][2]=sub_[i][3]=0;
            int s=shade_[i]-1; if(s>=0 && s<250) sub_[i][s>>6] |= (1ULL<<(s&63));
        }
        for(int idx=N-1; idx>=0; idx--){
            int v=order_[idx];
            if(par0[v]>=0){ int p=par0[v]; sub_[p][0]|=sub_[v][0]; sub_[p][1]|=sub_[v][1]; sub_[p][2]|=sub_[v][2]; sub_[p][3]|=sub_[v][3]; }
        }
        for(int i=0;i<N;i++){ up_[i][0] = (par0[i]<0? i: par0[i]); }
        for(int k=1;k<20;k++) for(int i=0;i<N;i++) up_[i][k] = up_[up_[i][k-1]][k-1];
        while(Q--){
            int a=rd(), b=rd();
            int x=a, y=b;
            if(dep_[x]<dep_[y]) swap(x,y);
            int d=dep_[x]-dep_[y];
            for(int k=19;k>=0;k--) if((d>>k)&1) x=up_[x][k];
            if(x!=y){
                for(int k=19;k>=0;k--) if(up_[x][k]!=up_[y][k]){ x=up_[x][k]; y=up_[y][k]; }
                x=up_[x][0];
            }
            printf("%d\n", __builtin_popcountll(sub_[x][0])+__builtin_popcountll(sub_[x][1])+__builtin_popcountll(sub_[x][2])+__builtin_popcountll(sub_[x][3]));
        }
    }
    return 0;
}
