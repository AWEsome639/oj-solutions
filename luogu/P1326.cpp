#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    ll S,T,N;
    while(scanf("%lld %lld %lld",&S,&T,&N)==3){
        // 最大：尽量多赢（每赢一场至少 1 球），剩余场次若还有余球则平
        ll w=min(N,S);
        ll rem=N-w;
        ll rest=S-w;
        ll d=min(rem,rest);
        ll mx=3*w + d;
        // 最小：尽量多输（每输一场至少让对手进 1 球），剩余场次尽量平
        ll l=min(N,T);
        ll rem2=N-l;
        ll rest2=S;          // 剩余球用于平局
        ll d2=min(rem2,rest2);
        ll mn=d2;            // 平局 1 分，输 0 分
        printf("%lld %lld\n", mx, mn);
    }
    return 0;
}
