#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<long long> h(N);
        long long sum = 0;
        for (int i = 0; i < N; ++i) { scanf("%lld", &h[i]); sum += h[i]; }
        long long surv = 0;
        for (int i = 0; i < N; ++i) {
            long long L = (i > 0) ? h[i-1] : 0;
            long long R = (i + 1 < N) ? h[i+1] : 0;
            if (h[i] > L && h[i] > R) surv += h[i] - max(L, R);
        }
        printf("%lld\n", sum - surv);
    }
    return 0;
}
