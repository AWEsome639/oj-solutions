#include <cstdio>
#include <unordered_map>
using namespace std;
int par[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    while(true){
        int n; if(scanf("%d",&n)!=1) break; if(n==-1) break;
        unordered_map<long long,int> id; id.reserve(1<<17);
        int V=0;
        for(int i=0;i<V;i++) par[i]=i;
        int comps=0;
        for(int i=0;i<n;i++){
            int x0,y0,x1,y1; scanf("%d %d %d %d",&x0,&y0,&x1,&y1);
            long long a=(long long)(x0+20000)*100000LL+(y0+20000);
            long long b=(long long)(x1+20000)*100000LL+(y1+20000);
            int ia;
            auto it=id.find(a);
            if(it==id.end()){ ia=V; id[a]=V; par[V]=V; V++; comps++; }
            else ia=it->second;
            int ib;
            it=id.find(b);
            if(it==id.end()){ ib=V; id[b]=V; par[V]=V; V++; comps++; }
            else ib=it->second;
            int ra=find(ia), rb=find(ib);
            if(ra!=rb){ par[ra]=rb; comps--; }
        }
        printf("%d\n", n - V + comps);
    }
    return 0;
}
