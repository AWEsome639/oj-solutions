// P1111 修复公路：N 个村庄、M 条公路各自在时间 t 修好，问最早什么时候所有村庄连通；否则 -1。
// 按时间升序加边 + 并查集，连通块数降到 1 时的时间即答案（同一时间的一批边处理完再判断也不影响答案）。
#include <cstdio>
#include <algorithm>
using namespace std;
static int par[1005];
static int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
struct E{int x,y,t;};
static E e[100005];
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=1;i<=n;i++) par[i]=i;
    for(int i=0;i<m;i++) scanf("%d %d %d",&e[i].x,&e[i].y,&e[i].t);
    sort(e,e+m,[](const E&a,const E&b){ return a.t<b.t; });
    if(n==1){ printf("0\n"); return 0; }   // 只有一个村庄，天然连通
    int comps=n;
    for(int i=0;i<m;i++){
        int a=find(e[i].x), b=find(e[i].y);
        if(a!=b){ par[a]=b; comps--; }
        if(comps==1){ printf("%d\n", e[i].t); return 0; }
    }
    printf("-1\n");
    return 0;
}
