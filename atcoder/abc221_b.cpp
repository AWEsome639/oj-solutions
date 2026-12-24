#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();

    // If already equal, output Yes
    if (S == T) {
        cout << "Yes" << endl;
        return 0;
    }

    // Find positions where S and T differ
    vector<int> diff;
    for (int i = 0; i < n; ++i) {
        if (S[i] != T[i]) {
            diff.push_back(i);
        }
    }

    // If there are exactly two differences and they are adjacent
    if (diff.size() == 2 && diff[1] == diff[0] + 1) {
        // Try swapping the adjacent characters in S
        swap(S[diff[0]], S[diff[1]]);
        if (S == T) {
            cout << "Yes" << endl;
            return 0;
        }
    }

    // Otherwise, not possible
    cout << "No" << endl;
    return 0;
}
