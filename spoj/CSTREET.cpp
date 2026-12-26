#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct DSU{
    vector<int> p, r;
    DSU(int n):p(n+1),r(n+1,0){ for(int i=1;i<=n;i++) p[i]=i; }
    int find(int x){ while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; } return x; }
    bool unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
        return true;
    }
};
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        ll price; int n,m;
        scanf("%lld %d %d",&price,&n,&m);
        struct E{int a,b; ll c;};
        vector<E> es(m);
        for(int i=0;i<m;i++) scanf("%d %d %lld",&es[i].a,&es[i].b,&es[i].c);
        sort(es.begin(), es.end(), [](const E&x,const E&y){ return x.c<y.c; });
        DSU dsu(n);
        ll sum=0; int used=0;
        for(auto &e: es){
            if(dsu.unite(e.a,e.b)){ sum+=e.c; if(++used==n-1) break; }
        }
        printf("%lld\n", sum*price);
    }
    return 0;
}
