#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &A[i]);
    }
    // Sort descending
    sort(A.rbegin(), A.rend());
    long long sum = 0;
    int k = 0;
    for (; k < N; ++k) {
        sum += A[k];
        // k present, sum proxies, need k + sum >= N
        if (sum + (long long)k >= N) {
            printf("%d\n", k + 1);
            return 0;
        }
    }
    // All must be present
    printf("%d\n", N);
    return 0;
}
