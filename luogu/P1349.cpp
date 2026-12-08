#include <cstdio>
using namespace std;
typedef long long ll;
ll p,q,a1,a2,n,m;
struct M{ ll v[2][2]; };
M mul(const M&x,const M&y){
    M r{};
    for(int i=0;i<2;i++)for(int j=0;j<2;j++){
        __int128 s=0;
        for(int k=0;k<2;k++) s += (__int128)x.v[i][k]*y.v[k][j];
        r.v[i][j]=(ll)(s%m);
    }
    return r;
}
M mpow(M b,ll e){
    M r{{1%m, 0, 0, 1%m}};
    while(e){ if(e&1) r=mul(r,b); b=mul(b,b); e>>=1; }
    return r;
}
int main(){
    if(scanf("%lld %lld %lld %lld %lld %lld",&p,&q,&a1,&a2,&n,&m)!=6)return 0;
    if(n==1){ printf("%lld\n", a1%m); return 0; }
    if(n==2){ printf("%lld\n", a2%m); return 0; }
    M base{{p%m, q%m, 1%m, 0}};
    M r=mpow(base, n-2);
    ll ans = ((__int128)r.v[0][0]*a2 + (__int128)r.v[0][1]*a1) % m;
    printf("%lld\n", ans%m);
    return 0;
}
