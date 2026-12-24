#include <bits/stdc++.h>
using namespace std;

// Check if the sequence is a permutation of (1, 2, ..., N)
int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    vector<bool> seen(N + 1, false); // seen[1..N]
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        // If out of range or already seen, it's not a permutation
        if (A[i] < 1 || A[i] > N || seen[A[i]]) {
            cout << "No" << endl;
            return 0;
        }
        seen[A[i]] = true;
    }
    cout << "Yes" << endl;
    return 0;
}
