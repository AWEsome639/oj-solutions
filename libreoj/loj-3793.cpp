#include <algorithm>
#include <cstdio>

const int SZ = 100005;

int us[SZ], them[SZ];

int bestOf(int *a, int *b, int n) {
    int la = 0, ra = n - 1, lb = 0, rb = n - 1, score = 0;
    while (la <= ra) {
        if (a[ra] > b[rb]) {
            score += 2;
            --ra;
            --rb;
        } else if (a[la] > b[lb]) {
            score += 2;
            ++la;
            ++lb;
        } else {
            if (a[la] == b[rb]) ++score;
            ++la;
            --rb;
        }
    }
    return score;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%d", &us[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &them[i]);
    std::sort(us, us + n);
    std::sort(them, them + n);
    int hi = bestOf(us, them, n);
    int lo = 2 * n - bestOf(them, us, n);
    printf("%d %d\n", hi, lo);
    return 0;
}
