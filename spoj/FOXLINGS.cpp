#include <cstdio>
#include <unordered_map>
using namespace std;
int par[200005];
int findp(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    long long N; int M;
    if(scanf("%lld %d",&N,&M)!=2) return 0;
    unordered_map<int,int> id; id.reserve(1<<18);
    int cnt=0; long long uni=0;
    for(int i=0;i<M;i++){
        int a,b; scanf("%d %d",&a,&b);
        auto getA=id.find(a); int ia;
        if(getA==id.end()){ ia=cnt; id[a]=cnt++; par[ia]=ia; } else ia=getA->second;
        auto getB=id.find(b); int ib;
        if(getB==id.end()){ ib=cnt; id[b]=cnt++; par[ib]=ib; } else ib=getB->second;
        int ra=findp(ia), rb=findp(ib);
        if(ra!=rb){ par[ra]=rb; uni++; }
    }
    printf("%lld\n", N-uni);
    return 0;
}
