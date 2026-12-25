#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<string> S(N);
    vector<int> T(N);

    // Read input
    for (int i = 0; i < N; ++i) {
        cin >> S[i] >> T[i];
    }

    set<string> seen; // To track strings that have appeared
    int best_score = -1;
    int best_index = -1;

    for (int i = 0; i < N; ++i) {
        if (seen.count(S[i]) == 0) {
            // This is an original submission
            if (T[i] > best_score) {
                best_score = T[i];
                best_index = i;
            }
            // If tie, keep the earliest (already earliest due to order)
            seen.insert(S[i]);
        }
    }

    // Output is 1-based index
    cout << (best_index + 1) << '\n';

    return 0;
}
