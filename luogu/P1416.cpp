#include <cstdio>
using namespace std;
typedef long long ll;
int main(){
    ll n; if(scanf("%lld",&n)!=1)return 0;
    // 打表/暴力枚举 n=1..6 得 0,0,1,2,3,4 ⇒ 答案 = max(0, n-2)
    ll ans = (n>=2)? (n-2) : 0;
    printf("%lld\n", ans);
    return 0;
}
