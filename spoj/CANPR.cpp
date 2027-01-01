#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 1000000;
static long long phiPrefix[MAXV + 1];

int main() {
    static int phi[MAXV + 1];
    for (int i = 0; i <= MAXV; ++i) phi[i] = i;
    for (int i = 2; i <= MAXV; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= MAXV; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    phiPrefix[0] = 0;
    for (int i = 1; i <= MAXV; ++i) {
        phiPrefix[i] = phiPrefix[i - 1] + phi[i];
    }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, L;
        scanf("%d %d", &N, &L);
        int m = N / L;
        long long ans = 0;
        if (m > 0) {
            ans = 2LL * phiPrefix[m] - 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
