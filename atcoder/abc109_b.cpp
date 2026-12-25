#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<string> W(N);
    set<string> used;
    for (int i = 0; i < N; ++i) {
        cin >> W[i];
    }
    used.insert(W[0]);
    for (int i = 1; i < N; ++i) {
        // Check if word is already used
        if (used.count(W[i])) {
            cout << "No" << endl;
            return 0;
        }
        // Check if first char matches last char of previous word
        if (W[i][0] != W[i-1].back()) {
            cout << "No" << endl;
            return 0;
        }
        used.insert(W[i]);
    }
    cout << "Yes" << endl;
    return 0;
}
