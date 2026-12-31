#include <cstdio>
#include <cmath>
typedef __int128 i128;
typedef long long ll;
static i128 isqrt128(i128 n){
    if (n <= 0) return 0;
    double guess = sqrt((double)n);
    i128 r = (i128)guess;
    if (r < 1) r = 1;
    while (r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--){
        unsigned long long k; scanf("%llu", &k);
        i128 kk = (i128)k;
        i128 d = 5 * kk * kk + 2 * kk + 1;   // (k+1)^2 + 4k^2
        i128 r = isqrt128(d);
        printf("%d\n", (r * r == d) ? 1 : 0);
    }
    return 0;
}
