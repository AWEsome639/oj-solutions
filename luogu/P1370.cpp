#include <cstdio>
#include <vector>
#include <map>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    // prev[i]：a[i] 上一次出现的位置
    vector<int> prev(n+1, 0);
    map<ll,int> last;
    for(int i=1;i<=n;i++){
        auto it=last.find(a[i]);
        prev[i] = (it==last.end()? 0 : it->second);
        last[a[i]]=i;
    }
    ll ans=0;
    vector<ll> g(n+1);
    for(int l=1;l<=n;l++){
        g[l-1]=1;
        for(int r=l;r<=n;r++){
            ll sub = (prev[r]>=l)? g[prev[r]-1] : 0;
            g[r]=(2*g[r-1]%MOD - sub + MOD)%MOD;
            ans=(ans+g[r])%MOD;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
