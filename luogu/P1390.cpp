#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // phi 线性筛 + 前缀和
    vector<int> phi(n+1), primes;
    vector<char> comp(n+1,0);
    phi[1]=1;
    for(int i=2;i<=n;i++){
        if(!comp[i]){ primes.push_back(i); phi[i]=i-1; }
        for(int p:primes){
            if((ll)i*p>n) break;
            comp[i*p]=1;
            if(i%p==0){ phi[i*p]=phi[i]*p; break; }
            phi[i*p]=phi[i]*(p-1);
        }
    }
    // 前缀 Phi(m) = Σ_{k=1..m} φ(k)
    vector<ll> pre(n+1,0);
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]+phi[i];
    // 答案 = Σ_{d=1}^{n} d * (Phi(n/d) - 1)
    ll ans=0;
    for(int d=1;d<=n;d++){
        int m=n/d;
        if(m<2) continue;
        ans += (ll)d*(pre[m]-1);
    }
    printf("%lld\n", ans);
    return 0;
}
