#include <bits/stdc++.h>
using namespace std;
struct DSU{
    vector<int> p,sz;
    DSU(int n):p(n+1),sz(n+1,1){for(int i=1;i<=n;i++)p[i]=i;}
    int find(int x){while(p[x]!=x){p[x]=p[p[x]];x=p[x];}return x;}
    void uni(int a,int b){a=find(a);b=find(b);if(a==b)return;if(sz[a]<sz[b])swap(a,b);p[b]=a;sz[a]+=sz[b];}
};
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,M; if(!(cin>>N>>M)) return 0;
    vector<array<int,3>> e(M);
    for(int i=0;i<M;i++){cin>>e[i][0]>>e[i][1]>>e[i][2];}
    sort(e.begin(),e.end(),[](const array<int,3>&x,const array<int,3>&y){return x[2]>y[2];});
    int Q; cin>>Q;
    vector<array<int,3>> q(Q);
    for(int i=0;i<Q;i++){int v,w;cin>>v>>w;q[i]={w,v,i};}
    sort(q.begin(),q.end(),[](const array<int,3>&x,const array<int,3>&y){return x[0]>y[0];});
    DSU dsu(N);
    vector<int> ans(Q);
    int ptr=0;
    for(int i=0;i<Q;i++){
        int w=q[i][0];
        while(ptr<M && e[ptr][2]>w){dsu.uni(e[ptr][0],e[ptr][1]);ptr++;}
        ans[q[i][2]]=dsu.sz[dsu.find(q[i][1])];
    }
    for(int i=0;i<Q;i++) cout<<ans[i]<<"\n";
    return 0;
}
