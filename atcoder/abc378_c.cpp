#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Map to store the most recent position of each value
    unordered_map<int, int> last_pos;
    vector<int> B(N);

    for (int i = 0; i < N; ++i) {
        // If A[i] has appeared before, set B[i] to its last position (1-based)
        if (last_pos.count(A[i])) {
            B[i] = last_pos[A[i]];
        } else {
            B[i] = -1;
        }
        // Update the last position of A[i] to current (1-based)
        last_pos[A[i]] = i + 1;
    }

    // Output the result
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << B[i];
    }
    cout << '\n';

    return 0;
}
