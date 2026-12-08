#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n,k;
    if(scanf("%d %d",&n,&k)!=2)return 0;
    const ll MOD=100003;
    vector<ll> f(n+1,0);
    f[0]=1;
    // f[i] = f[i-1] + f[i-2] + ... + f[i-k]（i>=1）
    ll window=0;
    for(int i=1;i<=n;i++){
        window=(window+f[i-1])%MOD;
        if(i-k-1>=0) window=(window-f[i-k-1]+MOD)%MOD;
        f[i]=window;
    }
    printf("%lld\n", f[n]%MOD);
    return 0;
}
