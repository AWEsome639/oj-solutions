#include <bits/stdc++.h>
using namespace std;
static const long long NEG = -(long long)4e18;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 1;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) scanf("%lld", &A[i]);
    int m = N / 2;
    if (N % 2 == 0) {
        long long c0 = A[0], c1 = A[1];
        for (int j = 2; j <= m; j++) {
            long long n0 = NEG, n1 = NEG;
            // previous state s -> current s2 ; s=1,s2=0 forbidden (adjacent)
            if (c0 != NEG) {
                n0 = max(n0, c0 + A[2 * (j - 1) + 0]);
                n1 = max(n1, c0 + A[2 * (j - 1) + 1]);
            }
            if (c1 != NEG) {
                n1 = max(n1, c1 + A[2 * (j - 1) + 1]);
            }
            c0 = n0; c1 = n1;
        }
        printf("%lld\n", max(c0, c1));
    } else {
        long long c0 = A[0], c1 = A[1], c2 = A[2];
        for (int j = 2; j <= m; j++) {
            long long n0 = NEG, n1 = NEG, n2 = NEG;
            if (c0 != NEG) {
                n0 = max(n0, c0 + A[2 * (j - 1) + 0]);
                n1 = max(n1, c0 + A[2 * (j - 1) + 1]);
                if (2 * (j - 1) + 2 < N) n2 = max(n2, c0 + A[2 * (j - 1) + 2]);
            }
            if (c1 != NEG) {
                n1 = max(n1, c1 + A[2 * (j - 1) + 1]);
                if (2 * (j - 1) + 2 < N) n2 = max(n2, c1 + A[2 * (j - 1) + 2]);
            }
            if (c2 != NEG) {
                if (2 * (j - 1) + 2 < N) n2 = max(n2, c2 + A[2 * (j - 1) + 2]);
            }
            c0 = n0; c1 = n1; c2 = n2;
        }
        printf("%lld\n", max(max(c0, c1), c2));
    }
    return 0;
}
