#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const ull MOD = 2370823708ULL;

static ull mulmod(ull a, ull b){ return (ull)((unsigned __int128)a * b % MOD); }
static ull pw(ull b, ull e){
    ull r = 1 % MOD; b %= MOD;
    while (e){ if (e & 1) r = mulmod(r, b); b = mulmod(b, b); e >>= 1; }
    return r;
}
int cb[8][8];
int main(){
    for (int i = 0; i <= 7; i++){ cb[i][0] = 1; for (int j = 1; j <= i; j++) cb[i][j] = cb[i-1][j-1] + (j <= i-1 ? cb[i-1][j] : 0); }
    long long n; unsigned long long N; int k;
    while (scanf("%lld %llu %d", &n, &N, &k) == 3){
        if (k > 7){ printf("0\n"); continue; }
        int lo = k < 1 ? 1 : k;
        ull row = 0;
        for (int j = lo; j <= 7; j++){
            ull s = 0;
            for (int i = 0; i <= j; i++){
                ull t = (ull)cb[j][i] * pw((ull)(j - i), N) % MOD;
                if (i & 1){ s = (s + MOD - t) % MOD; } else { s = (s + t) % MOD; }
            }
            row = (row + (ull)cb[7][j] * s) % MOD;
        }
        printf("%llu\n", pw(row, (ull)n));
    }
    return 0;
}
