#include <bits/stdc++.h>
using namespace std;

// Function to compute the previous permutation in lex order
int main() {
    int N;
    cin >> N;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) cin >> P[i];

    // Implement prev_permutation manually (since std::prev_permutation is C++20)
    // Find the largest index i such that P[i-1] > P[i]
    int i = N - 1;
    while (i > 0 && P[i-1] <= P[i]) --i;

    // Now, P[i-1] > P[i], and P[i..N-1] is non-decreasing
    // Find the largest index j >= i such that P[j] < P[i-1]
    int j = N - 1;
    while (P[j] >= P[i-1]) --j;

    // Swap P[i-1] and P[j]
    swap(P[i-1], P[j]);

    // Reverse P[i..N-1]
    reverse(P.begin() + i, P.end());

    // Output the result
    for (int k = 0; k < N; ++k) {
        if (k) cout << ' ';
        cout << P[k];
    }
    cout << endl;
    return 0;
}
