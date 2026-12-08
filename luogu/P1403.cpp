#include <cstdio>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // Σ_{i=1..n} f(i) = Σ_{d=1..n} ⌊n/d⌋
    ll ans=0;
    for(int d=1;d<=n;d++) ans += n/d;
    printf("%lld\n", ans);
    return 0;
}
