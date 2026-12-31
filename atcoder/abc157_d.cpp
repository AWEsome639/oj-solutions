#include <cstdio>
#include <vector>
using namespace std;
int par[100005], sz[100005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ a=find(a); b=find(b); if(a==b) return; if(sz[a]<sz[b]){int t=a;a=b;b=t;} par[b]=a; sz[a]+=sz[b]; }
int main(){
    int n,m,k; scanf("%d %d %d",&n,&m,&k);
    for(int i=1;i<=n;i++){ par[i]=i; sz[i]=1; }
    vector<int> fa(n+1,0);
    for(int i=0;i<m;i++){ int a,b; scanf("%d %d",&a,&b); uni(a,b); fa[a]++; fa[b]++; }
    vector<pair<int,int>> bl(k);
    for(int i=0;i<k;i++) scanf("%d %d",&bl[i].first,&bl[i].second);
    vector<int> blk(n+1,0);
    for(int i=0;i<k;i++){ if(find(bl[i].first)==find(bl[i].second)){ blk[bl[i].first]++; blk[bl[i].second]++; } }
    for(int i=1;i<=n;i++){
        int ans=sz[find(i)]-1-fa[i]-blk[i];
        printf("%d%c", ans, i==n?'\n':' ');
    }
    return 0;
}
