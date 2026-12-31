#include <cstdio>
typedef unsigned long long ull;
static const ull MOD = 3367900313ULL;
int main(){
    // x^2 - 24 y^2 = 1 with x = 6n-1 ; fundamental solution (5,1)
    // recurrence x' = 5x + 24y, y' = x + 5y
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--){
        int r; scanf("%d", &r);
        ull xm = 5 % MOD, ym = 1 % MOD;     // mod MOD
        int x6 = 5;                          // mod 6
        int found = 1;
        ull ans = 1;                         // r = 1 -> 1
        while (found < r){
            ull nx = ((__uint128_t)5 * xm + (__uint128_t)24 * ym) % MOD;
            ull ny = ((__uint128_t)xm + (__uint128_t)5 * ym) % MOD;
            xm = nx; ym = ny;
            x6 = (5 * x6 + 0) % 6;           // x' = 5x + 24y  (mod 6: 24y = 0)
            if (x6 == 5){ found++; ans = (ull)((__uint128_t)ym * ym % MOD); }
        }
        printf("%llu\n", ans);
    }
    return 0;
}
