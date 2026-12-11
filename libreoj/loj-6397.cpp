#include <cstdio>
typedef unsigned long long u64;
const u64 MOD = 2148473648ULL;

static void mult(const u64 *a, int da, const u64 *b, int db, u64 *c, int &dc) {
    dc = da + db;
    for (int i = 0; i <= dc; ++i) c[i] = 0;
    for (int i = 0; i <= da; ++i) {
        if (a[i] == 0) continue;
        for (int j = 0; j <= db; ++j) {
            if (b[j] == 0) continue;
            c[i + j] = (c[i + j] + a[i] * b[j] % MOD) % MOD;
        }
    }
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        u64 dim[4];
        for (int i = 0; i < 4; ++i) scanf("%llu", &dim[i]);
        u64 cur[16], nxt[16], a[16], b[16];
        cur[0] = 1;
        int deg = 0;
        for (int k = 0; k < 4; ++k) {
            int db;
            if (dim[k] == 1) {
                a[0] = 0; a[1] = 0; a[2] = 1; db = 2;
            } else {
                a[0] = (dim[k] - 2) % MOD; a[1] = 2; db = 1;
            }
            mult(cur, deg, a, db, nxt, deg);
            for (int i = 0; i <= deg; ++i) cur[i] = nxt[i];
        }
        for (int i = 0; i < 9; ++i) {
            if (i) printf(" ");
            printf("%llu", i <= deg ? cur[i] : 0ULL);
        }
        printf("\n");
    }
    return 0;
}
