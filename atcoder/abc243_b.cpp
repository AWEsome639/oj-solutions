#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    // Count same value at same position
    int same_pos = 0;
    for (int i = 0; i < N; ++i) {
        if (A[i] == B[i]) ++same_pos;
    }

    // Build set for B for fast lookup
    unordered_map<int, int> posB;
    for (int i = 0; i < N; ++i) {
        posB[B[i]] = i;
    }

    // Count same value at different positions
    int diff_pos = 0;
    for (int i = 0; i < N; ++i) {
        auto it = posB.find(A[i]);
        if (it != posB.end() && it->second != i) {
            ++diff_pos;
        }
    }

    cout << same_pos << endl;
    cout << diff_pos << endl;
    return 0;
}
