#include <cstdio>
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long n,k;
        scanf("%lld %lld",&n,&k);
        for(long long i=0;i<k;i++){ long long x,y,z; scanf("%lld %lld %lld",&x,&y,&z); }
        // total cells n^4; game always fills the board -> first player wins iff (n^4-k) odd
        long long parity = ((n % 2) - (k % 2) + 2) % 2; // (n - k) mod 2 == (n^4 - k) mod 2
        puts(parity ? "YES" : "NO");
    }
    return 0;
}
