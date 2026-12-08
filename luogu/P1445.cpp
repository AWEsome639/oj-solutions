#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // 1/x+1/y=1/n!  <=>  (x-n!)(y-n!) = (n!)^2
    // 解数 = Π (2·e_p(n!) + 1)  （p 遍历不超过 n 的素数）
    vector<char> comp(n+1,0);
    vector<int> primes;
    for(int i=2;i<=n;i++){
        if(!comp[i]) primes.push_back(i);
        for(int p:primes){
            if((ll)i*p>n) break;
            comp[i*p]=1;
            if(i%p==0) break;
        }
    }
    ll ans=1;
    for(int p:primes){
        ll e=0, q=p;
        while(q<=n){ e += n/q; if(q > n/p) break; q*=p; }
        ans = ans * ((2*e+1)%MOD) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
