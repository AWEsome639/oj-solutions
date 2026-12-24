#include <bits/stdc++.h>
using namespace std;

// Find the smallest non-negative integer not in the array
int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    // Use a boolean array to mark which numbers are present
    vector<bool> present(2001, false);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        if (A[i] >= 0 && A[i] <= 2000) {
            present[A[i]] = true;
        }
    }
    // Find the smallest non-negative integer not present
    for (int i = 0; i <= 2000; ++i) {
        if (!present[i]) {
            cout << i << endl;
            return 0;
        }
    }
    // If all numbers 0..2000 are present, answer is 2001
    cout << 2001 << endl;
    return 0;
}
