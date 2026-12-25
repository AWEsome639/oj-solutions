#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> C(N-1), S(N-1), F(N-1);
    for (int i = 0; i < N-1; ++i) {
        cin >> C[i] >> S[i] >> F[i];
    }
    // For each starting station
    for (int i = 0; i < N; ++i) {
        int t = 0;
        // Simulate from station i to N
        for (int j = i; j < N-1; ++j) {
            // Wait until the next train departs
            if (t <= S[j]) {
                t = S[j];
            } else {
                int wait = (F[j] - (t - S[j]) % F[j]) % F[j];
                t += wait;
            }
            t += C[j];
        }
        cout << t << endl;
    }
    return 0;
}
