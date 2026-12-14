#include <cstdio>

typedef long long i64;
static const i64 MOD = 2148473648LL;

/* Each side length gives a polynomial in the number of creamed faces:
   s == 1 -> x^2, s == 2 -> 2x, s >= 3 -> (s-2) + 2x.
   Their product holds the counts for 0..8 creamed faces. */
static void buildPoly(int s, i64 *poly, int &deg) {
    if (s == 1) {
        poly[0] = 0; poly[1] = 0; poly[2] = 1; deg = 2;
    } else if (s == 2) {
        poly[0] = 0; poly[1] = 2; poly[2] = 0; deg = 1;
    } else {
        poly[0] = s - 2; poly[1] = 2; poly[2] = 0; deg = 1;
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int side[4];
        for (int k = 0; k < 4; ++k) scanf("%d", &side[k]);

        i64 cur[9] = {0};
        cur[0] = 1;
        int curDeg = 0;

        for (int k = 0; k < 4; ++k) {
            i64 p[3]; int d;
            buildPoly(side[k], p, d);
            i64 nxt[9] = {0};
            for (int i = 0; i <= curDeg; ++i) {
                if (!cur[i]) continue;
                for (int j = 0; j <= d; ++j) {
                    if (!p[j]) continue;
                    nxt[i + j] = (nxt[i + j] + cur[i] % MOD * (p[j] % MOD)) % MOD;
                }
            }
            curDeg += d;
            for (int i = 0; i < 9; ++i) cur[i] = nxt[i];
        }

        for (int t = 0; t <= 8; ++t) {
            printf("%lld", (t <= curDeg ? cur[t] : 0));
            if (t < 8) putchar(' ');
        }
        putchar('\n');
    }
    return 0;
}
