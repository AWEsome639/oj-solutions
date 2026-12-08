#include <cstdio>
#include <vector>
using namespace std;
int fa[400005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
    int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
    vector<vector<int>> g(n);
    for(int i=0;i<m;i++){int a,b;scanf("%d%d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
    int k;scanf("%d",&k);
    vector<int> d(k),ans(k+1);
    vector<char> alive(n,1);
    for(int i=0;i<k;i++){scanf("%d",&d[i]);alive[d[i]]=0;}
    for(int i=0;i<n;i++)fa[i]=i;
    int comp=0;
    for(int i=0;i<n;i++)if(alive[i]){comp++;for(int v:g[i])if(alive[v]&&find(i)!=find(v)){fa[find(i)]=find(v);comp--;}}
    ans[k]=comp;
    for(int i=k-1;i>=0;i--){
        int u=d[i]; alive[u]=1; comp++;
        for(int v:g[u])if(alive[v]){int a=find(u),b=find(v);if(a!=b){fa[a]=b;comp--;}}
        ans[i]=comp;
    }
    for(int i=0;i<=k;i++)printf("%d\n",ans[i]);
    return 0;
}
