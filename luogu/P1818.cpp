#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    double Xd,Yd; long long N;
    while(scanf("%lf %lf %lld",&Xd,&Yd,&N)==3){
        ll X10=(ll)llround(Xd*10), Y10=(ll)llround(Yd*10);
        // 现实总分 S 满足 S/N < X+0.05，最坏取最大 S
        // 20S < N*(2X10+1)
        ll num = N*(2*X10+1) - 1;
        ll S = num/20;
        if(S > 10*N) S = 10*N;
        // 需要 (S+k)/(N+k) < Y+0.05  <=> 20(S+k) < (N+k)(2Y10+1)
        // 20S - (2Y10+1)N < k*(2Y10-19)
        ll A = 20*S - (2*Y10+1)*N;
        ll B = 2*Y10 - 19;
        ll ans;
        if(B<=0){ ans = 0; }
        else{
            if(A<0) ans=0;
            else ans = A/B + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
