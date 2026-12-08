#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int n;
vector<ll> a;
vector<char> used;
vector<vector<ll>> g;
ll S;
ll colSum[8], d1, d2;
bool found=false;
bool dfs(int pos){
    if(pos==n*n){
        if(d1!=S||d2!=S) return false;
        for(int j=0;j<n;j++) if(colSum[j]!=S) return false;
        found=true; return true;
    }
    int r=pos/n, c=pos%n;
    for(int k=0;k<n*n;k++){
        if(used[k]) continue;
        // 同值去重（相同数字只试第一个未用的）
        if(k>0 && a[k]==a[k-1] && !used[k-1]) continue;
        ll v=a[k];
        ll ncol=colSum[c]+v;
        if(ncol>S) continue;
        ll nd1=d1, nd2=d2;
        if(r==c){ nd1+=v; if(nd1>S) continue; }
        if(r+c==n-1){ nd2+=v; if(nd2>S) continue; }
        used[k]=1; g[r][c]=v; colSum[c]=ncol;
        ll od1=d1, od2=d2; d1=nd1; d2=nd2;
        bool ok=true;
        if(c==n-1){
            // 行结束，检查行和
            ll rs=0; for(int j=0;j<n;j++) rs+=g[r][j];
            if(rs!=S) ok=false;
        }
        if(ok && dfs(pos+1)) return true;
        d1=od1; d2=od2; colSum[c]=ncol-v; used[k]=0;
    }
    return false;
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    a.resize(n*n);
    ll tot=0;
    for(int i=0;i<n*n;i++){ if(scanf("%lld",&a[i])!=1) return 0; tot+=a[i]; }
    if(tot%n!=0){ printf("-1\n"); return 0; }
    S=tot/n;
    sort(a.begin(), a.end());
    used.assign(n*n,0);
    g.assign(n, vector<ll>(n,0));
    d1=d2=0;
    for(int j=0;j<n;j++) colSum[j]=0;
    if(!dfs(0)){ printf("-1\n"); return 0; }
    printf("%lld\n", S);
    for(int i=0;i<n;i++){ for(int j=0;j<n;j++) printf("%lld%c", g[i][j], j==n-1?'\n':' '); }
    return 0;
}
