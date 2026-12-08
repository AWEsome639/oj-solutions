#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n);
    int mx=1;
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; mx=max(mx,a[i]); }
    vector<int> spf(mx+1,0), primes;
    for(int i=2;i<=mx;i++){
        if(!spf[i]){ spf[i]=i; primes.push_back(i); }
        for(int p:primes){ if((ll)i*p>mx) break; spf[i*p]=p; if(i%p==0) break; }
    }
    map<int, vector<pair<int,int>>> perP;
    for(int i=0;i<n;i++){
        int x=a[i];
        while(x>1){ int p=spf[x], c=0; while(x%p==0){ x/=p; c++; } perP[p].push_back({i,c}); }
    }
    const ll INF=(ll)4e18;
    ll ans=0;
    for(auto&kv:perP){
        ll p=kv.first;
        auto&v=kv.second;
        int m=v.size();
        int maxe=0; for(auto&t:v) maxe=max(maxe,t.second);
        int K=maxe+1;   // k 最多到 maxe
        // dp[k][flag]：当前位剩余指数>0 的标志 flag
        vector<vector<ll>> dp(K, vector<ll>(2, INF)), nd;
        // 初始化第 0 个元素
        int e0=v[0].second;
        bool adj01 = (m>1 && v[0].first+1==v[1].first);
        for(int k=0;k<=e0;k++){
            if(!adj01 && k!=0) break;
            int rem=e0-k;
            dp[k][rem>0?1:0]=min(dp[k][rem>0?1:0], p*(ll)k);
        }
        for(int j=1;j<m;j++){
            int ej=v[j].second;
            bool prevAdj = (v[j-1].first+1==v[j].first);
            bool nextAdj = (j+1<m && v[j].first+1==v[j+1].first);
            nd.assign(K, vector<ll>(2, INF));
            for(int kp=0;kp<K;kp++)for(int f=0;f<2;f++){
                if(dp[kp][f]>=INF) continue;
                if(!prevAdj && kp!=0) continue;
                for(int k=0;k<=ej;k++){
                    if(!nextAdj && k!=0) break;
                    int rem=ej-kp-k;
                    if(rem<0) break;
                    if(prevAdj && f && rem>0) continue;   // 相邻两位不能同时剩余 >0
                    ll c=dp[kp][f]+p*(ll)k;
                    int nf=rem>0?1:0;
                    if(c<nd[k][nf]) nd[k][nf]=c;
                }
            }
            dp=nd;
        }
        ll best=INF;
        for(int k=0;k<K;k++) if(k==0) for(int f=0;f<2;f++) best=min(best, dp[k][f]);
        if(best>=INF){ best=0; }
        ans+=best;
    }
    printf("%lld\n", ans);
    return 0;
}
