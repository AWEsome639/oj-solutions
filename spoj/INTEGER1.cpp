#include <cstdio>
#include <cmath>
typedef unsigned long long ull;
typedef long long ll;
static int mu[61];
static void initmu(){
    int p[61]; for(int i=0;i<=60;i++){mu[i]=1;p[i]=0;}
    mu[1]=1;
    for(int i=2;i<=60;i++){
        int x=i, cnt=0, sq=0;
        for(int d=2;(ll)d*d<=x;d++) if(x%d==0){ int e=0; while(x%d==0){x/=d;e++;} if(e>1) sq=1; cnt++; }
        if(x>1) cnt++;
        mu[i] = sq?0:((cnt%2)?-1:1);
    }
}
static ull iroot(ull n, int k){
    if(n<2) return n;
    if(k==2){ ull r=(ull)sqrtl((long double)n); while(( __int128)(r+1)*(r+1)<=n) r++; while((__int128)r*r>n) r--; return r; }
    long double lg = logl((long double)n)/(long double)k;
    ull r = (ull)expl(lg);
    if(r<1) r=1;
    for(int it=0; it<200; it++){
        __int128 pw=1; bool over=false;
        for(int i=0;i<k;i++){ pw*=r; if(pw>(__int128)n*4){over=true;break;} }
        if(over || pw>(__int128)n){ r--; if(r==0) return 0; continue; }
        __int128 q=1; over=false;
        for(int i=0;i<k;i++){ q*=(r+1); if(q>(__int128)n*4){over=true;break;} }
        if(!over && q<=(__int128)n){ r++; continue; }
        return r;
    }
    return r;
}
static ull f(ull M){ /* count of y in [2,M] that are NOT perfect powers */
    if(M<2) return 0;
    ll c = (ll)M - 1;
    for(int k=2;k<=60;k++){
        if(mu[k]==0) continue;
        ull r = iroot(M,k);
        if(r<1) continue;
        c += (ll)mu[k]*((ll)r-1);
    }
    return (ull)c;
}
int main(){
    initmu();
    ll a,b;
    while(scanf("%lld %lld",&a,&b)==2){
        if(a==0&&b==0) break;
        ull lo=(ull)(a-1), hi=(ull)b;
        unsigned long long ans = (ull)(b-a+1);
        for(int m=2;m<=60;m++){
            ull rb = iroot(hi,m);
            if(rb<2) break;
            ull ra = iroot(lo,m);
            ull cnt = f(rb) - f(ra);
            ans += (ull)(m-1)*cnt;
        }
        printf("%llu\n", ans);
    }
    return 0;
}
