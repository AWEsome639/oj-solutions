#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
int main(){
    int n,m,k;
    if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
    int K=k+1;
    vector<vector<int>> a(n, vector<int>(m));
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){ if(scanf("%d",&a[i][j])!=1) return 0; }
    // dp[cell][d][t]: t=0 表示下一步该 a 吸，t=1 表示下一步该 uim 吸
    int S=2*K;
    vector<vector<ll>> prev(m, vector<ll>(S,0)), cur(m, vector<ll>(S,0));
    ll ans=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++) for(int s=0;s<S;s++) cur[j][s]=0;
        for(int j=0;j<m;j++){
            int v=a[i][j]%K;
            // 从 (i,j) 作为起点：a 先吸
            cur[j][v*2+1]=(cur[j][v*2+1]+1)%MOD;
            // 从上方/左方转移
            for(int t=0;t<2;t++)for(int d=0;d<K;d++){
                ll x=prev[j][d*2+t];
                if(j>0) x=(x+cur[j-1][d*2+t])%MOD;
                if(!x) continue;
                int nd,nt;
                if(t==0){ nd=(d+v)%K; nt=1; }
                else    { nd=(d-v+K)%K; nt=0; }
                cur[j][nd*2+nt]=(cur[j][nd*2+nt]+x)%MOD;
            }
            // 以该格结束且差为 0、最后一步由 uim 吸（t=0）
            ans=(ans+cur[j][0*2+0])%MOD;
        }
        prev=cur;
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
