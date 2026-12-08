#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int N,K; ll D,S;
    while(scanf("%d %d %lld %lld",&N,&K,&D,&S)==4){
        vector<ll> T(K),Z(K);
        for(int i=0;i<K;i++){ if(scanf("%lld %lld",&T[i],&Z[i])!=2) return 0; }
        const ll INF=(ll)4e18;
        vector<ll> dp(N+1, INF);
        dp[0]=0;
        for(int i=0;i<K;i++){
            if(T[i]>S) continue;          // 赶不上比赛的车忽略
            vector<ll> nd=dp;             // 不坐这辆
            for(int j=0;j<=N;j++){
                if(dp[j]>=INF/2) continue;
                ll maxx=min<long long>(Z[i], N-j);
                for(ll x=1;x<=maxx;x++){
                    ll v=dp[j]+D+x*T[i];
                    if(v<nd[j+x]) nd[j+x]=v;
                }
            }
            dp=nd;
        }
        if(dp[N]>=INF/2) printf("impossible\n");
        else printf("%lld\n", dp[N]);
    }
    return 0;
}
