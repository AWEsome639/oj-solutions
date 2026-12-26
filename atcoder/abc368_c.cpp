#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    long long T = 0;
    for (int i = 0; i < N; ++i) {
        long long h;
        scanf("%lld", &h);
        // Any 3 consecutive turns contain exactly one multiple of 3, so they
        // always deal 1 + 1 + 3 = 5 damage regardless of the current phase.
        long long blocks = h / 5;
        T += blocks * 3;
        h -= blocks * 5;
        while (h > 0) {
            ++T;
            h -= (T % 3 == 0) ? 3 : 1;
        }
    }
    printf("%lld\n", T);
    return 0;
}
