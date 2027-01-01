#include <bits/stdc++.h>
using namespace std;
struct DSU{
    vector<int> p, sz;
    DSU(int n):p(n+1),sz(n+1,1){ for(int i=0;i<=n;i++) p[i]=i; }
    int find(int x){ while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; } return x; }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int n; cin>>n;
        vector<array<long long,3>> e;
        e.reserve(max(0,n-1));
        for(int i=0;i<n-1;i++){
            int u,v; long long w; cin>>u>>v>>w;
            e.push_back({w,(long long)u,(long long)v});
        }
        sort(e.begin(),e.end(),[](const array<long long,3>&a,const array<long long,3>&b){ return a[0]>b[0]; });
        DSU d(n);
        unsigned long long tot=0;
        for(auto &ed:e){
            int u=(int)ed[1], v=(int)ed[2];
            int ru=d.find(u), rv=d.find(v);
            if(ru==rv) continue;
            unsigned long long a=(unsigned long long)d.sz[ru], b=(unsigned long long)d.sz[rv];
            tot += (unsigned long long)ed[0]*a*b;
            if(d.sz[ru]<d.sz[rv]) swap(ru,rv);
            d.p[rv]=ru; d.sz[ru]+=d.sz[rv];
        }
        cout<< 2ULL*tot <<"\n";
    }
    return 0;
}
