#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, D, X;
    cin >> N >> D >> X;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    int total = X;
    // For each participant
    for (int i = 0; i < N; ++i) {
        // The participant eats on days: 1, A[i]+1, 2*A[i]+1, ...
        // Number of times: floor((D-1)/A[i]) + 1
        total += (D - 1) / A[i] + 1;
    }
    cout << total << endl;
    return 0;
}
