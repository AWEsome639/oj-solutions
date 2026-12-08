#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
int a[9][9], pre[9][9];
int n;
ll memo[9][9][9][9][24];
bool vis[9][9][9][9][24];
int sumRect(int x1,int y1,int x2,int y2){
    return pre[x2][y2]-pre[x1-1][y2]-pre[x2][y1-1]+pre[x1-1][y1-1];
}
ll sq(ll v){ return v*v; }
ll solve(int x1,int y1,int x2,int y2,int k){
    if(k==1) return sq((ll)sumRect(x1,y1,x2,y2));
    ll &res=memo[x1][y1][x2][y2][k];
    if(vis[x1][y1][x2][y2][k]) return res;
    vis[x1][y1][x2][y2][k]=true;
    res=(ll)4e18;
    // 横切（沿行切）
    for(int x=x1;x<x2;x++){
        for(int t=1;t<k;t++){
            ll v=solve(x1,y1,x,y2,t)+solve(x+1,y1,x2,y2,k-t);
            if(v<res) res=v;
        }
    }
    // 竖切（沿列切）
    for(int y=y1;y<y2;y++){
        for(int t=1;t<k;t++){
            ll v=solve(x1,y1,x2,y,t)+solve(x1,y+1,x2,y2,k-t);
            if(v<res) res=v;
        }
    }
    return res;
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    for(int i=1;i<=8;i++)for(int j=1;j<=8;j++){ if(scanf("%d",&a[i][j])!=1) return 0; }
    for(int i=1;i<=8;i++)for(int j=1;j<=8;j++)
        pre[i][j]=a[i][j]+pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1];
    memset(vis,0,sizeof(vis));
    printf("%lld\n", solve(1,1,8,8,n));
    return 0;
}
