#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;
static double dp[1005][1005];
static long long xs[1005], ys[1005];
struct P{ long long x,y; int id; } p[1005];
double dist(int a,int b){
    double dx=(double)xs[a]-xs[b], dy=(double)ys[a]-ys[b];
    return sqrt(dx*dx+dy*dy);
}
bool cmp(const P&a,const P&b){ return a.x<b.x; }
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++) scanf("%lld %lld",&p[i].x,&p[i].y);
    if(n<=1){ printf("0.00\n"); return 0; }
    sort(p,p+n,cmp);
    for(int i=0;i<n;i++){ xs[i]=p[i].x; ys[i]=p[i].y; }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) dp[i][j]=1e18;
    dp[0][1]=dist(0,1);
    for(int j=2;j<n;j++){
        for(int i=0;i<=j-2;i++) dp[i][j]=dp[i][j-1]+dist(j-1,j);
        double bestv=1e18;
        for(int k=0;k<=j-2;k++){
            double v=dp[k][j-1]+dist(k,j);
            if(v<bestv) bestv=v;
        }
        dp[j-1][j]=bestv;
    }
    double ans = dp[n-2][n-1] + dist(n-2,n-1);
    printf("%.2f\n", ans);
    return 0;
}
