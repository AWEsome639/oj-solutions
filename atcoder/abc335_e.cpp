#include <bits/stdc++.h>
using namespace std;
static int p_[200005];
int find_(int x){ while(p_[x]!=x){ p_[x]=p_[p_[x]]; x=p_[x]; } return x; }
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    static int A[200005];
    for(int i=0;i<N;i++) scanf("%d",&A[i]);
    static int eu[200005], ev[200005];
    for(int i=0;i<M;i++){ scanf("%d %d",&eu[i],&ev[i]); --eu[i]; --ev[i]; }
    for(int i=0;i<N;i++) p_[i]=i;
    for(int i=0;i<M;i++) if(A[eu[i]]==A[ev[i]]){
        int a=find_(eu[i]), b=find_(ev[i]);
        if(a!=b) p_[a]=b;
    }
    vector<int> gid(N,-1), gval;
    for(int i=0;i<N;i++){
        int g=find_(i);
        if(gid[g]==-1){ gid[g]=gval.size(); gval.push_back(A[g]); }
        gid[i]=gid[g];
    }
    int G=gval.size();
    vector<vector<int>> adj(G);
    for(int i=0;i<M;i++){
        int gu=gid[eu[i]], gv=gid[ev[i]];
        if(gu==gv) continue;
        if(A[eu[i]]<A[ev[i]]) adj[gu].push_back(gv);
        else adj[gv].push_back(gu);
    }
    vector<int> order(G);
    for(int i=0;i<G;i++) order[i]=i;
    sort(order.begin(),order.end(),[&](int a,int b){ return gval[a]<gval[b]; });
    static int dp[200005];
    for(int i=0;i<G;i++) dp[i]=-1;
    dp[gid[0]]=1;
    for(int oi=0; oi<G; oi++){
        int g=order[oi];
        if(dp[g]<0) continue;
        for(int nx: adj[g]) if(dp[nx]<dp[g]+1) dp[nx]=dp[g]+1;
    }
    int t=gid[N-1];
    printf("%d\n", dp[t]<0?0:dp[t]);
    return 0;
}
