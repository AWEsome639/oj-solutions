// P1669 [USACO04DEC] Bad Cowtractors S
// 最大生成树：按费用降序加边 + 并查集；选满 N-1 条即输出总和，否则 -1。
#include <cstdio>
#include <algorithm>
using namespace std;
struct E{int u,v,c;};
static E e[20005];
static int par[1005];
static int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=0;i<m;i++) scanf("%d %d %d",&e[i].u,&e[i].v,&e[i].c);
    sort(e,e+m,[](const E&a,const E&b){ return a.c>b.c; });
    for(int i=1;i<=n;i++) par[i]=i;
    long long sum=0; int cnt=0;
    for(int i=0;i<m && cnt<n-1;i++){
        int a=find(e[i].u), b=find(e[i].v);
        if(a!=b){ par[a]=b; sum+=e[i].c; cnt++; }
    }
    printf("%lld\n", cnt==n-1? sum : -1);
    return 0;
}
