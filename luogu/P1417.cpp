#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
struct Item{ ll a,b,c; };
int main(){
    int T,n;
    if(scanf("%d %d",&T,&n)!=2)return 0;
    vector<Item> it(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&it[i].a)!=1) return 0; }
    for(int i=0;i<n;i++){ if(scanf("%lld",&it[i].b)!=1) return 0; }
    for(int i=0;i<n;i++){ if(scanf("%lld",&it[i].c)!=1) return 0; }
    // 交换论证：i 在 j 前更好 ⇔ b_i*c_j > b_j*c_i
    sort(it.begin(), it.end(), [](const Item&x,const Item&y){
        return (__int128)x.b*y.c > (__int128)y.b*x.c;
    });
    const ll NEG=-(ll)4e18;
    vector<ll> dp(T+1, NEG);
    dp[0]=0;
    for(int i=0;i<n;i++){
        for(int t=T;t>=it[i].c;t--){
            if(dp[t-it[i].c]<=NEG/2) continue;
            ll val=dp[t-it[i].c] + it[i].a - (ll)t*it[i].b;
            if(val>dp[t]) dp[t]=val;
        }
    }
    ll best=NEG;
    for(int t=0;t<=T;t++) if(dp[t]>best) best=dp[t];
    printf("%lld\n", best);
    return 0;
}
