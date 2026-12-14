#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
typedef long long ll;

ll modpow(ll a,ll e){ll r=1;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}

struct Mat { ll a,b,c,d; };
Mat mul(Mat A,Mat B){
    return Mat{
        (A.a*B.a+A.b*B.c)%MOD,
        (A.a*B.b+A.b*B.d)%MOD,
        (A.c*B.a+A.d*B.c)%MOD,
        (A.c*B.b+A.d*B.d)%MOD
    };
}

int main(){
    ll n,x,a,b;
    scanf("%lld%lld%lld%lld",&n,&x,&a,&b);
    if(n==0){printf("1\n");return 0;}
    if(n==1){printf("1\n");return 0;}
    ll invx=modpow(x,MOD-2);
    ll G2=((a+x)%MOD)*invx%MOD;
    if(n==2){printf("%lld\n",G2);return 0;}
    ll m1=((a+x)%MOD)*invx%MOD;
    ll m2=b*invx%MOD;
    Mat M={m1,m2,1,0}, R={1,0,0,1};
    ll e=n-2;
    while(e){
        if(e&1) R=mul(R,M);
        M=mul(M,M); e>>=1;
    }
    ll ans=(R.a*G2+R.b*1)%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(log n), Memory: O(1)
