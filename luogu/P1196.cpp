#include <cstdio>
#include <cmath>
using namespace std;
const int N=30005;
int fa[N],sz[N],d[N];
int find(int x){
    if(fa[x]==x) return x;
    int p=fa[x];
    int r=find(p);
    d[x]+=d[p];
    return fa[x]=r;
}
int main(){
    for(int i=1;i<N;i++){fa[i]=i;sz[i]=1;d[i]=0;}
    int T; if(scanf("%d",&T)!=1) return 0;
    char op[2];int x,y;
    while(T--){
        scanf("%s%d%d",op,&x,&y);
        if(op[0]=='M'){
            int a=find(x),b=find(y);
            if(a!=b){fa[a]=b;d[a]=sz[b];sz[b]+=sz[a];}
        }else{
            if(find(x)!=find(y)) puts("-1");
            else printf("%d\n",abs(d[x]-d[y])-1);
        }
    }
    return 0;
}
