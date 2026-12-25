#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<long long> S(N), A(N);
    for (int i = 0; i < N; ++i) cin >> S[i];

    // A_1 = S_1
    A[0] = S[0];
    // For k >= 2: A_k = S_k - S_{k-1}
    for (int i = 1; i < N; ++i) {
        A[i] = S[i] - S[i-1];
    }

    // Output the sequence A
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << A[i];
    }
    cout << endl;
    return 0;
}
