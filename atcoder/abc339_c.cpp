#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of stops
    int N;
    scanf("%d", &N);

    // Vector to store changes at each stop
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        scanf("%lld", &A[i]);
    }

    // Compute prefix sums and track the minimum prefix sum
    long long sum = 0;
    long long min_prefix = 0; // Minimum prefix sum (including 0 at start)
    for (int i = 0; i < N; ++i) {
        sum += A[i];
        if (sum < min_prefix) min_prefix = sum;
    }

    // The minimal initial passengers needed to keep non-negative at all times
    // is at least -min_prefix
    long long min_initial = -min_prefix;

    // The current number of passengers is min_initial + total sum of A
    long long answer = min_initial + sum;

    printf("%lld\n", answer);
    return 0;
}
