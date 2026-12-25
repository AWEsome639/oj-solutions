#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<int> digits(N, -1); // -1 means unset

    bool invalid = false;
    for (int i = 0; i < M; ++i) {
        int s, c;
        cin >> s >> c;
        --s; // 0-based index
        if (digits[s] == -1) {
            digits[s] = c;
        } else if (digits[s] != c) {
            invalid = true;
        }
    }

    // Check for leading zero
    if (N > 1 && digits[0] == 0) invalid = true;

    // If no constraints, and N==1, answer is 0
    if (invalid) {
        cout << -1 << endl;
        return 0;
    }

    // Fill unset digits
    for (int i = 0; i < N; ++i) {
        if (digits[i] == -1) {
            if (i == 0 && N > 1) digits[i] = 1;
            else digits[i] = 0;
        }
    }

    // Output the number
    for (int i = 0; i < N; ++i) cout << digits[i];
    cout << endl;
    return 0;
}
