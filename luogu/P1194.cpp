#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct E{int u,v,w;};
int f[1005];
int find(int x){return f[x]==x?x:f[x]=find(f[x]);}
int main(){
    int A,B; if(scanf("%d%d",&A,&B)!=2) return 0;
    vector<E> e;
    for(int i=1;i<=B;i++){ e.push_back({0,i,A}); f[i]=i; }
    f[0]=0;
    for(int i=1;i<=B;i++)for(int j=1;j<=B;j++){
        int w;scanf("%d",&w);
        if(i<j && w>0 && w<A) e.push_back({i,j,w});
    }
    sort(e.begin(),e.end(),[](const E&a,const E&b){return a.w<b.w;});
    long long ans=0;int cnt=0;
    for(auto &x:e){
        int a=find(x.u),b=find(x.v);
        if(a!=b){f[a]=b;ans+=x.w;cnt++;}
    }
    // 每个连通块用 A 价买一件再连其余，已由 0-i 边覆盖
    printf("%lld\n",ans);
    return 0;
}
