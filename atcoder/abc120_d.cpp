#include <bits/stdc++.h>
using namespace std;
int par[200005]; long long sz[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<int> A(m),B(m);
    for(int i=0;i<m;i++) scanf("%d %d",&A[i],&B[i]);
    for(int i=1;i<=n;i++){par[i]=i;sz[i]=1;}
    long long total=1LL*n*(n-1)/2, cur=0;
    vector<long long> ans(m+1);
    ans[m]=total;
    for(int j=m;j>=1;j--){
        int x=find(A[j-1]),y=find(B[j-1]);
        if(x!=y){
            cur+=sz[x]*sz[y];
            if(sz[x]<sz[y]) swap(x,y);
            par[y]=x; sz[x]+=sz[y];
        }
        ans[j-1]=total-cur;
    }
    for(int i=1;i<=m;i++) printf("%lld\n",ans[i]);
    return 0;
}
