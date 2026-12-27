#include <bits/stdc++.h>
// RAIN3 - Rain
// For each block, generate a[1..N] as per formula
// Find minimal length of any contiguous subarray with sum > M, answer is minlen-1 (or N if none)

using namespace std;

int main() {
    int B;
    scanf("%d", &B);
    while (B--) {
        long long s0, t0;
        int N;
        long long M;
        scanf("%lld %lld %d %lld", &s0, &t0, &N, &M);

        vector<int> a(N);
        long long s = s0, t = t0;
        for (int i = 0; i < N; ++i) {
            s = (78901 + 31 * s) % 699037;
            t = (23456 + 64 * t) % 2097151;
            int aval = (int)((s % 100 + 1) * (t % 100 + 1));
            a[i] = aval;
        }

        int minlen = N + 1;
        long long sum = 0;
        int l = 0;
        for (int r = 0; r < N; ++r) {
            sum += a[r];
            while (sum > M) {
                minlen = min(minlen, r - l + 1);
                sum -= a[l];
                ++l;
            }
        }
        if (minlen == N + 1) {
            printf("%d\n", N);
        } else {
            printf("%d\n", minlen - 1);
        }
    }
    return 0;
}
