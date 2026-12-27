#include <bits/stdc++.h>
using namespace std;

// Cumulative Sum Query (CSUMQ)
// Input: N numbers, Q queries asking sum in [i, j] (inclusive, 0-based)
// Output: For each query, print the sum in [i, j] (inclusive)

int main() {
    int N;
    scanf("%d", &N);
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &a[i]);
    }
    // Compute prefix sums: prefix[i] = sum of a[0]..a[i-1]
    vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] + a[i];
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int i, j;
        scanf("%d %d", &i, &j);
        if (i > j) { int t = i; i = j; j = t; }
        // sum in [i, j] = prefix[j+1] - prefix[i]
        printf("%lld\n", prefix[j + 1] - prefix[i]);
    }
    return 0;
}
