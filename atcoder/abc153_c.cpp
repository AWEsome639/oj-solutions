#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N, K;
    scanf("%d %d", &N, &K);
    vector<long long> H(N);
    for (int i = 0; i < N; ++i) {
        scanf("%lld", &H[i]);
    }

    // Sort healths in descending order
    sort(H.begin(), H.end(), greater<long long>());

    // Use Special Move on K monsters with highest health
    long long attack_sum = 0;
    for (int i = K; i < N; ++i) {
        attack_sum += H[i];
    }

    // Output the result
    printf("%lld\n", attack_sum);
    return 0;
}
