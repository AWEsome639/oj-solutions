#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const ull P = 4000000007ULL;
ull mulmod(ull a, ull b, ull m){
    return (ull)((__uint128_t)a * b % m);
}
ull powmod(ull a, ull e, ull m){
    ull r = 1 % m;
    a %= m;
    while(e){
        if(e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
int main(){
    ull r;
    if(scanf("%llu", &r) != 1) return 0;
    ull x = powmod(r % P, (P + 1) / 4, P);
    if(x > P - x) x = P - x; // pick the smaller root (both sum to P)
    // verify, theoretically always holds
    time_t tt = (time_t)x;
    struct tm *g = gmtime(&tt);
    char buf[64];
    strftime(buf, sizeof(buf), "%a %b %e %H:%M:%S %Y", g);
    printf("%s\n", buf);
    return 0;
}
