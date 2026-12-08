#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int T; if(scanf("%d",&T)!=1)return 0;
    while(T--){
        int N,M;
        if(scanf("%d %d",&N,&M)!=2)return 0;
        vector<vector<ll>> a(N, vector<ll>(M,0));
        for(int i=0;i<N;i++)for(int j=0;j<M;j++){ if(scanf("%lld",&a[i][j])!=1) return 0; }
        int full=1<<M;
        // 每行内部不冲突的掩码 + 其权值
        vector<int> masks;
        vector<ll> val(full,0);
        for(int m=0;m<full;m++){
            if(m & (m<<1)) continue;
            masks.push_back(m);
            ll s=0;
            for(int j=0;j<M;j++) if(m>>j&1) s+=a[0][j];
            val[m]=s;
        }
        // dp[prev][cur]：上一行掩码 prev、当前行掩码 cur 的最大和
        const ll NEG=-(ll)4e18;
        vector<vector<ll>> dp(full, vector<ll>(full, NEG));
        for(int m:masks){
            ll s=0;
            for(int j=0;j<M;j++) if(m>>j&1) s+=a[0][j];
            dp[0][m]=s;   // 第 0 行（视上一行为空）
        }
        for(int i=1;i<N;i++){
            // 预计算本行各掩码权值
            vector<ll> w(full,0);
            for(int m:masks){ ll s=0; for(int j=0;j<M;j++) if(m>>j&1) s+=a[i][j]; w[m]=s; }
            vector<vector<ll>> nd(full, vector<ll>(full, NEG));
            for(int pm:masks){
                for(int cm:masks){
                    if(dp[pm][cm]<NEG/2) continue;
                    if(cm & pm) continue;
                    if(cm & (pm<<1)) continue;
                    if(pm & (cm<<1)) continue;
                    for(int nm:masks){
                        if(nm & cm) continue;
                        if(nm & (cm<<1)) continue;
                        if(cm & (nm<<1)) continue;
                        ll v=dp[pm][cm]+w[nm];
                        if(v>nd[cm][nm]) nd[cm][nm]=v;
                    }
                }
            }
            dp=nd;
        }
        ll ans=0;
        for(int pm=0;pm<full;pm++)for(int cm=0;cm<full;cm++) ans=max(ans, dp[pm][cm]);
        printf("%lld\n", ans);
    }
    return 0;
}
