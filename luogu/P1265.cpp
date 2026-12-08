#include <cstdio>
#include <vector>
#include <cmath>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> x(n), y(n);
    for(int i=0;i<n;i++){ if(scanf("%lld %lld",&x[i],&y[i])!=2) return 0; }
    // Prim 求 MST（完全图，距离为欧氏距离）
    vector<double> d(n, 1e18);
    vector<char> vis(n,0);
    d[0]=0;
    double ans=0;
    for(int it=0;it<n;it++){
        int u=-1;
        for(int i=0;i<n;i++) if(!vis[i] && (u<0 || d[i]<d[u])) u=i;
        vis[u]=1; ans+=d[u];
        for(int v=0;v<n;v++) if(!vis[v]){
            double dx=(double)(x[u]-x[v]), dy=(double)(y[u]-y[v]);
            double w=sqrt(dx*dx+dy*dy);
            if(w<d[v]) d[v]=w;
        }
    }
    printf("%.2f\n", ans);
    return 0;
}
