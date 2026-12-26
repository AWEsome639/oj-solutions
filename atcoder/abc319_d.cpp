#include <bits/stdc++.h>
using namespace std;

// Function to check if we can fit the words into at most M lines with width W
bool can_fit(const vector<long long>& L, int N, int M, long long W) {
    int lines = 1;
    long long curr = 0;
    for (int i = 0; i < N; ++i) {
        if (L[i] > W) return false; // Single word too long
        if (curr == 0) {
            curr = L[i];
        } else {
            if (curr + 1 + L[i] <= W) {
                curr += 1 + L[i];
            } else {
                ++lines;
                curr = L[i];
            }
        }
    }
    return lines <= M;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<long long> L(N);
    long long maxL = 0, sumL = 0;
    for (int i = 0; i < N; ++i) {
        scanf("%lld", &L[i]);
        maxL = max(maxL, L[i]);
        sumL += L[i];
    }
    // Lower bound: maxL
    // Upper bound: sumL + (N-1) (all words in one line)
    long long left = maxL, right = sumL + N - 1;
    while (left < right) {
        long long mid = left + (right - left) / 2;
        if (can_fit(L, N, M, mid)) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    printf("%lld\n", left);
    return 0;
}
