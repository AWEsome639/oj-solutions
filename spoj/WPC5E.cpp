#include <bits/stdc++.h>
using namespace std;

// Fast IO
inline int read_int() {
    int x = 0, c = getchar(), neg = 0;
    while (c < '0' || c > '9') { if (c == '-') neg = 1; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return neg ? -x : x;
}

int main() {
    int T;
    T = read_int();
    while (T--) {
        int n;
        n = read_int();
        vector<long long> A(n + 1); // 1-based indexing
        for (int i = 1; i <= n; ++i) {
            A[i] = read_int();
        }
        // For each i, consider four expressions:
        // S1 = i^2 + A(i)^2
        // S2 = i^2 - A(i)^2
        // S3 = -i^2 + A(i)^2
        // S4 = -i^2 - A(i)^2
        // For each, max - min is a candidate for answer

        long long max1 = LLONG_MIN, min1 = LLONG_MAX;
        long long max2 = LLONG_MIN, min2 = LLONG_MAX;
        long long max3 = LLONG_MIN, min3 = LLONG_MAX;
        long long max4 = LLONG_MIN, min4 = LLONG_MAX;

        for (int i = 1; i <= n; ++i) {
            long long ii = 1LL * i * i;
            long long aa = A[i] * A[i];
            long long s1 = ii + aa;
            long long s2 = ii - aa;
            long long s3 = -ii + aa;
            long long s4 = -ii - aa;
            if (s1 > max1) max1 = s1;
            if (s1 < min1) min1 = s1;
            if (s2 > max2) max2 = s2;
            if (s2 < min2) min2 = s2;
            if (s3 > max3) max3 = s3;
            if (s3 < min3) min3 = s3;
            if (s4 > max4) max4 = s4;
            if (s4 < min4) min4 = s4;
        }
        long long ans = max({max1 - min1, max2 - min2, max3 - min3, max4 - min4});
        printf("%lld\n", ans);
    }
    return 0;
}
