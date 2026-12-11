#include <cstdio>
#include <algorithm>
using namespace std;

int card[1000005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &card[i]);
    sort(card, card + n);
    long long best = 0;   /* f[i]: lead when cards 0..i-1 are left */
    for (int i = 0; i < n; ++i) {
        long long take = (long long)card[i] - best;
        if (take > best) best = take;
    }
    printf("%lld\n", best);
    return 0;
}
