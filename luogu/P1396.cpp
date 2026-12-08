#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct E{int u,v,w;};
int par[100005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int n,m,s,t;
    if(scanf("%d %d %d %d",&n,&m,&s,&t)!=4)return 0;
    vector<E> e(m);
    for(int i=0;i<m;i++){ if(scanf("%d %d %d",&e[i].u,&e[i].v,&e[i].w)!=3) return 0; }
    for(int i=1;i<=n;i++) par[i]=i;
    sort(e.begin(), e.end(), [](const E&a,const E&b){ return a.w<b.w; });
    for(int i=0;i<m;i++){
        int ru=find(e[i].u), rv=find(e[i].v);
        if(ru!=rv) par[ru]=rv;
        if(find(s)==find(t)){ printf("%d\n", e[i].w); return 0; }
    }
    return 0;
}
