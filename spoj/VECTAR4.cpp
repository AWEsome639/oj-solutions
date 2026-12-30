#include <cstdio>
#include <algorithm>
typedef unsigned long long ull;
typedef __int128 lll;
static ull cap(ull D){ /* max enemies in D days = floor((D+1)^2/4) */
    lll x = (lll)(D + 1);
    x = x * x / 4;
    return (ull)x;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ull N; scanf("%llu",&N);
        ull lo = 1, hi = 3000000000ULL;
        while(lo < hi){
            ull mid = lo + (hi - lo) / 2;
            if(cap(mid) >= N) hi = mid; else lo = mid + 1;
        }
        printf("%llu\n", lo);
    }
    return 0;
}
