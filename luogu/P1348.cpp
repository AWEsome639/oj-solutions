#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
// n = x^2 - y^2 = (x-y)(x+y) 可表示 ⇔ n % 4 != 2（n 可为负/零，0=0-0）
ll f(ll x){   // [0, x] 内 Couple number 个数
    if(x<0) return 0;
    ll q=x/4, r=x%4;
    ll res=q*3;             // 每个完整 4 周期内有 3 个（余数 0,1,3）
    if(r>=1) res++;         // 4q+1
    if(r>=3) res++;         // 4q+3
    return res;
}
ll g(ll lo,ll hi){          // [lo, hi] 内个数
    if(hi<lo) return 0;
    // 先数正数部分
    ll res=0;
    if(hi>=0) res += f(hi) - f(max(lo,0LL)-1);
    if(lo<0){
        // 负数：n 为负时，n%4!=2（C 语言取模符号问题，按绝对值判断）
        ll l=max(lo, hi<0?hi:0), r=min(hi,-1LL);
        if(l<=r){
            // |n| 的余数 != 2 ⇔ n%4 != 2（负数用正数化）
            ll cnt=r-l+1;
            ll bad=0;
            for(ll n=l;n<=r;n++) if(((n%4)+4)%4==2) bad++;
            res += cnt-bad;
        }
    }
    return res;
}
int main(){
    ll a,b;
    if(scanf("%lld %lld",&a,&b)!=2)return 0;
    if(a>b) swap(a,b);
    printf("%lld\n", g(a,b));
    return 0;
}
