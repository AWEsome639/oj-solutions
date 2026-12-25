#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N;
    long long X;
    cin >> N >> X;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Use unordered_set for fast lookup
    unordered_set<long long> s;
    for (int i = 0; i < N; ++i) {
        s.insert(A[i]);
    }

    // Check for any A_i such that (A_i - X) exists in the set
    for (int i = 0; i < N; ++i) {
        if (s.count(A[i] - X)) {
            cout << "Yes" << endl;
            return 0;
        }
    }

    // If no such pair found
    cout << "No" << endl;
    return 0;
}
