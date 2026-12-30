#include <cstdio>
typedef unsigned long long ull;
typedef __int128 lll;
const ull MOD=1000000009ULL;

ull pw(ull b, ull e){
    b%=MOD; ull r=1;
    while(e){ if(e&1ULL) r=(ull)((lll)r*b%MOD); b=(ull)((lll)b*b%MOD); e>>=1; }
    return r;
}

int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ull n; if(scanf("%llu",&n)!=1) return 0;
        ull pm = (ull)((n-1ULL)%(MOD-1ULL));
        ull e = (ull)((lll)pm*pm%(MOD-1ULL));
        printf("%llu\n", pw(n%MOD, e));
    }
    return 0;
}
