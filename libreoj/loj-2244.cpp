#include <cstdio>

int main(){
    int n;
    unsigned long long m;
    if (scanf("%d %llu", &n, &m) != 2) return 0;
    unsigned long long f0 = 0, f1 = 0x7FFFFFFFFFFFFFFFULL;
    char op[8];
    unsigned long long t;
    for (int i = 0; i < n; i++) {
        scanf("%s %llu", op, &t);
        if (op[0] == 'A') { f0 &= t; f1 &= t; }
        else if (op[0] == 'O') { f0 |= t; f1 |= t; }
        else { f0 ^= t; f1 ^= t; }
    }
    unsigned long long ans = 0, used = 0;
    for (int b = 62; b >= 0; b--) {
        unsigned long long bit = 1ULL << b;
        if ((f0 >> b) & 1ULL) ans |= bit;                    /* x 该位取 0 就能得到 1，白赚 */
        else if (((f1 >> b) & 1ULL) && used + bit <= m) {    /* 需要花 2^b 才拿到 1 */
            ans |= bit;
            used += bit;
        }
    }
    printf("%llu\n", ans);
    return 0;
}
