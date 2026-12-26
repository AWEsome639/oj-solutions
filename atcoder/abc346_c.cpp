#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of integers from l to r (inclusive)
long long range_sum(long long l, long long r) {
    if (l > r) return 0;
    return (r - l + 1) * (l + r) / 2;
}

int main() {
    // Read input
    int N;
    long long K;
    scanf("%d %lld", &N, &K);
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        scanf("%lld", &A[i]);
    }

    // Remove duplicates and sort
    sort(A.begin(), A.end());
    A.erase(unique(A.begin(), A.end()), A.end());

    long long ans = 0;
    long long prev = 0;
    for (size_t i = 0; i < A.size(); ++i) {
        if (A[i] > K) break;
        // Sum numbers between prev+1 and A[i]-1
        ans += range_sum(prev + 1, A[i] - 1);
        prev = A[i];
    }
    // Sum numbers between prev+1 and K
    ans += range_sum(prev + 1, K);

    printf("%lld\n", ans);
    return 0;
}
