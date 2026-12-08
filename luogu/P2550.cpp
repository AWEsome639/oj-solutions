// P2550 AHOI2001 lottery draw
// The 7 winning numbers come first, then n tickets with 7 numbers each.
// Count how many of the user numbers hit, and tally prizes 7 down to 1 hit.
// Pure ASCII source. C++14. n is below 1000, values are in [1, 33].
#include <cstdio>

int mark[40];
int prize[10];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < 7; ++i) {
        int v;
        scanf("%d", &v);
        mark[v] = 1;
    }
    for (int i = 0; i < n; ++i) {
        int hit = 0;
        for (int j = 0; j < 7; ++j) {
            int v;
            scanf("%d", &v);
            if (mark[v]) ++hit;
        }
        if (hit > 0) ++prize[hit];
    }
    for (int k = 7; k >= 1; --k) {
        printf("%d", prize[k]);
        if (k > 1) printf(" ");
    }
    printf("\n");
    return 0;
}
