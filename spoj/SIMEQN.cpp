#include <bits/stdc++.h>
using namespace std;

// Function to compute C(n+3,3) if n>=0, else 0
long long F(int n) {
    if (n < 0) return 0;
    long long x = n + 3;
    return x * (x - 1) * (x - 2) / 6;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, A, B, C;
        scanf("%d%d%d%d", &N, &A, &B, &C);
        int up[3] = {A + 1, B + 1, C + 1};
        long long ans = 0;
        // Inclusion-Exclusion over subsets of {A+1, B+1, C+1}
        for (int mask = 0; mask < 8; ++mask) {
            int sum = 0, bits = 0;
            for (int i = 0; i < 3; ++i) {
                if (mask & (1 << i)) {
                    sum += up[i];
                    ++bits;
                }
            }
            long long sign = (bits % 2 == 0) ? 1 : -1;
            ans += sign * F(N - sum);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
