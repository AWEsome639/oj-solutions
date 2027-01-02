#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ll T1,T2; if(scanf("%lld %lld",&T1,&T2)!=2) return 0;
    ll A1,A2,B1,B2; scanf("%lld %lld",&A1,&A2); scanf("%lld %lld",&B1,&B2);
    ll s1 = A1-B1, s2 = A2-B2;
    ll u = s1*T1;              // 一个周期内 T1 时刻的相对位置
    ll v = u + s2*T2;          // 一个周期末的相对位置
    if(v==0){ puts("infinity"); return 0; }
    if(u==0){ puts("0"); return 0; }   // 理论上不会发生（A1!=B1）
    if((u>0)==(v>0)){ puts("0"); return 0; }
    // u、v 异号
    ll num = (u<0 ? -u : u), den = (v<0 ? -v : v);
    ll q = num/den;
    ll ans;
    if(num % den == 0) ans = 2*q;
    else ans = 1 + 2*q;
    printf("%lld\n",ans);
    return 0;
}
