#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    // 三角形：第 i 行(1..n) 有 n-i+1 块
    vector<vector<ll>> a(n+1);
    for(int i=1;i<=n;i++){
        a[i].resize(n-i+2);   // 1..n-i+1
        for(int j=1;j<=n-i+1;j++){ if(scanf("%lld",&a[i][j])!=1) return 0; }
    }
    // 按「列」组织：列 j 由 (1,j),(2,j),...,(n-j+1,j) 组成
    vector<vector<ll>> colPre(n+2);   // colPre[j][h] = 列 j 前 h 个之和
    vector<int> len(n+2,0);
    for(int j=1;j<=n;j++){
        int L=n-j+1;
        len[j]=L;
        colPre[j].assign(L+1,0);
        for(int h=1;h<=L;h++) colPre[j][h]=colPre[j][h-1]+a[h][j];
    }
    int maxB=n*(n+1)/2;
    if(m>maxB) m=maxB;
    const ll NEG=-(ll)4e18;
    // dp[h][b]：当前列取前 h 个、共 b 块的最大得分
    vector<vector<ll>> dp(n+2, vector<ll>(m+1, NEG));
    for(int h=0;h<=len[1] && h<=m;h++) dp[h][h]=colPre[1][h];
    for(int j=2;j<=n;j++){
        // 前缀最大：pref[t][b] = max_{h<=t} dp[h][b]
        vector<vector<ll>> pref(n+2, vector<ll>(m+1, NEG));
        for(int t=0;t<=len[j-1];t++){
            for(int b=0;b<=m;b++){
                pref[t][b]=dp[t][b];
                if(t>0 && pref[t-1][b]>pref[t][b]) pref[t][b]=pref[t-1][b];
            }
        }
        vector<vector<ll>> nd(n+2, vector<ll>(m+1, NEG));
        for(int h=0;h<=len[j];h++){
            int lim=min(h+1, len[j-1]);
            for(int b=0;b+h<=m;b++){
                ll base=pref[lim][b];
                if(base<=NEG/2) continue;
                ll val=base+colPre[j][h];
                if(val>nd[h][b+h]) nd[h][b+h]=val;
            }
        }
        dp=nd;
    }
    ll ans=NEG;
    for(int h=0;h<=len[n];h++) for(int b=0;b<=m;b++) if(dp[h][b]>ans) ans=dp[h][b];
    printf("%lld\n", ans);
    return 0;
}
