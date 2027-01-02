#include <bits/stdc++.h>
using namespace std;
struct Fenwick{
    int n; vector<int> t, tid;
    void init(int n_){ n=n_; t.assign(n+1,0); tid.assign(n+1,-1); }
    void upd(int i,int v,int id){
        for(;i<=n;i+=i&-i){ if(v>t[i]){ t[i]=v; tid[i]=id; } }
    }
    pair<int,int> qr(int i){ // prefix max over [1..i]
        int bv=0, bi=-1;
        for(;i>0;i-=i&-i){ if(t[i]>bv){ bv=t[i]; bi=tid[i]; } }
        return {bv,bi};
    }
};
int main(){
    int H,W,N; if(scanf("%d %d %d",&H,&W,&N)!=3) return 0;
    vector<int> R(N),C(N);
    for(int i=0;i<N;i++) scanf("%d %d",&R[i],&C[i]);
    vector<int> ord(N); for(int i=0;i<N;i++) ord[i]=i;
    sort(ord.begin(),ord.end(),[&](int p,int q){
        if(R[p]!=R[q]) return R[p]<R[q];
        return C[p]<C[q];
    });
    // coordinate compress C
    vector<int> cs=C; sort(cs.begin(),cs.end()); cs.erase(unique(cs.begin(),cs.end()),cs.end());
    Fenwick fw; fw.init(cs.size());
    vector<int> dp(N,0), par(N,-1);
    int best=-1, bestv=0;
    for(int k=0;k<N;k++){
        int id=ord[k];
        int pos=int(lower_bound(cs.begin(),cs.end(),C[id])-cs.begin())+1;
        // prefix up to pos-1 (strictly smaller C)
        pair<int,int> q=fw.qr(pos);
        dp[id]=q.first+1; par[id]=q.second;
        if(dp[id]>bestv){ bestv=dp[id]; best=id; }
        // delay update? Since same R with equal C impossible; but same C different R would chain incorrectly.
        fw.upd(pos,dp[id],id);
    }
    // rebuild path
    vector<int> path;
    for(int cur=best;cur!=-1;cur=par[cur]) path.push_back(cur);
    reverse(path.begin(),path.end());
    string res;
    int cr=1, cc=1;
    for(int id: path){
        while(cr<R[id]){ res.push_back('D'); cr++; }
        while(cc<C[id]){ res.push_back('R'); cc++; }
    }
    while(cr<H){ res.push_back('D'); cr++; }
    while(cc<W){ res.push_back('R'); cc++; }
    printf("%d\n%s\n",bestv,res.c_str());
    return 0;
}
