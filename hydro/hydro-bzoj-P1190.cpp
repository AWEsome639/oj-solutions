/* BZOJ P1190 [HNOI2007] Dream Island Jewel
 *
 * Every item weight has the form a * 2^b with 1 <= a <= 10, 0 <= b <= 30.
 * Group the items by b and do a layered 0/1 knapsack.
 *
 * F_b[j] = best value using items with exponent <= b when the available
 * capacity is j * 2^b + (W mod 2^b).
 *
 * Moving from level b-1 to level b:
 *   G[j] = max over k <= 2*j + bit_{b-1} of F_{b-1}[k]
 * because (2*j + bit_{b-1}) * 2^(b-1) + (W mod 2^(b-1)) is exactly
 * j * 2^b + (W mod 2^b).  Then run a plain 0/1 knapsack for the items
 * whose exponent is b, with j measured in units of 2^b.
 *
 * After level 31 the state F_31[0] has capacity
 * 0 * 2^31 + (W mod 2^31) = W, so the answer is F_31[0].
 *
 * MAXJ = 2048 is safe: there are at most 100 items and every a <= 10,
 * so the number of capacity units that can ever be used is <= 1000.
 */
#include <cstdio>
#include <cstring>

typedef long long ll;

static const int MAXJ = 2048;
static ll f[MAXJ + 1];
static ll g[MAXJ + 1];
static int cnt[32];
static int aw[32][105];
static ll av[32][105];

int main() {
    int n;
    ll W;
    while (scanf("%d %lld", &n, &W) == 2) {
        if (n == -1 && W == -1) break;
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; ++i) {
            ll w, val;
            scanf("%lld %lld", &w, &val);
            int b = 0;
            while (b < 30 && (w & 1LL) == 0) {
                w >>= 1;
                ++b;
            }
            aw[b][cnt[b]] = (int)w;
            av[b][cnt[b]] = val;
            ++cnt[b];
        }

        for (int j = 0; j <= MAXJ; ++j) f[j] = 0;
        for (int t = 0; t < cnt[0]; ++t) {
            int ww = aw[0][t];
            ll vv = av[0][t];
            for (int j = MAXJ; j >= ww; --j)
                if (f[j - ww] + vv > f[j]) f[j] = f[j - ww] + vv;
        }

        for (int b = 1; b <= 31; ++b) {
            int bit = (int)((W >> (b - 1)) & 1LL);
            for (int j = 0; j <= MAXJ; ++j) {
                int k = 2 * j + bit;
                if (k > MAXJ) k = MAXJ;
                g[j] = f[k];
            }
            for (int j = 0; j <= MAXJ; ++j) f[j] = g[j];
            if (b <= 30) {
                for (int t = 0; t < cnt[b]; ++t) {
                    int ww = aw[b][t];
                    ll vv = av[b][t];
                    for (int j = MAXJ; j >= ww; --j)
                        if (f[j - ww] + vv > f[j]) f[j] = f[j - ww] + vv;
                }
            }
        }
        printf("%lld\n", f[0]);
    }
    return 0;
}
