#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353;
int main(){
    int n;
    scanf("%d",&n);
    if(n<=1){ printf("0\n"); return 0; }
    vector<int> deg(n,0);
    vector<pair<int,int>> edges(n-1);
    for(int i=0;i<n-1;i++){
        int x,y; scanf("%d %d",&x,&y); --x;--y;
        edges[i]={x,y}; deg[x]++; deg[y]++;
    }
    vector<int> off(n+1,0);
    for(int i=0;i<n;i++) off[i+1]=off[i]+deg[i];
    vector<int> adj(off[n]);
    vector<int> cur(off);
    for(size_t i=0;i<edges.size();i++){
        int x=edges[i].first, y=edges[i].second;
        adj[cur[x]++]=y; adj[cur[y]++]=x;
    }
    vector<int> parent(n,-1), order; order.reserve(n);
    order.push_back(0); parent[0]=-2;
    for(size_t i=0;i<order.size();i++){
        int u=order[i];
        for(int k=off[u];k<off[u+1];k++){
            int v=adj[k];
            if(parent[v]==-1){ parent[v]=u; order.push_back(v); }
        }
    }
    vector<long long> Qv(n,1), Qd(n,0), Pv(n,1), Pd(n,0);
    for(int oi=n-1;oi>=0;oi--){
        int u=order[oi];
        long long Qu=1,Qdu=0,Pu=1,Pdu=0;
        for(int k=off[u];k<off[u+1];k++){
            int v=adj[k];
            if(parent[v]!=u) continue;
            long long a=Qv[v],ad=Qd[v],b=Pv[v],bd=Pd[v];
            long long cv=(long long)n*b%MOD, cd=(long long)n*bd%MOD;
            long long cQv,cQd,cPv,cPd;
            cQv=Qu*cv%MOD; cQd=(Qu*cd+Qdu*cv)%MOD;
            cPv=Pu*cv%MOD; cPd=(Pu*cd+Pdu*cv)%MOD;
            long long t1v,t1d,t2v,t2d;
            t1v=Qu*a%MOD; t1d=(Qu*ad+Qdu*a)%MOD;
            long long kQv=t1v, kQd=(t1v+t1d)%MOD;
            t1v=Pu*a%MOD; t1d=(Pu*ad+Pdu*a)%MOD;
            t2v=Qu*b%MOD; t2d=(Qu*bd+Qdu*b)%MOD;
            long long sv=(t1v+t2v)%MOD, sd=(t1d+t2d)%MOD;
            long long kPv=sv, kPd=(sv+sd)%MOD;
            Qu=(cQv+kQv)%MOD; Qdu=(cQd+kQd)%MOD;
            Pu=(cPv+kPv)%MOD; Pdu=(cPd+kPd)%MOD;
        }
        Qv[u]=Qu; Qd[u]=Qdu; Pv[u]=Pu; Pd[u]=Pdu;
    }
    long long invn=1, base=n%MOD, exp=MOD-2;
    while(exp){ if(exp&1) invn=invn*base%MOD; base=base*base%MOD; exp>>=1; }
    long long ans=2*Pd[0]%MOD*invn%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n), Memory: O(n)
