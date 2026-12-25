#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) {
        cin >> P[i];
    }
    // Q[q_idx] = value
    vector<int> Q(N);
    // For each i (1-based), set Q[P[i]-1] = i+1-1 = i
    for (int i = 0; i < N; ++i) {
        Q[P[i] - 1] = i + 1;
    }
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << Q[i];
    }
    cout << '\n';
    return 0;
}
