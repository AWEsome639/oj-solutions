#include <cstdio>
#include <cmath>
typedef unsigned long long u64;
typedef long double ld;
static inline u64 pm16(int e, u64 m){
    u64 r = 1 % m, b = 16 % m;
    while(e){
        if(e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}
static ld ser(int j, int n){
    ld s = 0.0L;
    u64 m = j;
    for(int k = 0; k <= n; ++k, m += 8) s += (ld)pm16(n - k, m) / (ld)m;
    ld sc = 1.0L;
    for(int k = n + 1; ; ++k){
        sc /= 16.0L;
        if(sc < 1e-22L) break;
        s += sc / (ld)((u64)8 * k + j);
    }
    return s;
}
static int dg(int n){
    ld x = 4.0L * ser(1, n) - 2.0L * ser(4, n) - ser(5, n) - ser(6, n);
    x -= floorl(x);
    if(x < 0) x += 1.0L;
    int d = (int)(x * 16.0L);
    return d > 15 ? 15 : (d < 0 ? 0 : d);
}
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    const char *hx = "0123456789ABCDEF";
    char out[64];
    for(int i = 0; i < t; ++i){ int a; scanf("%d",&a); out[i] = a == 0 ? '3' : hx[dg(a - 1)]; }
    out[t] = 0; puts(out);
    return 0;
}
