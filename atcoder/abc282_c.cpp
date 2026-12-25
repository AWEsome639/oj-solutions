#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N;
    string S;
    cin >> N >> S;

    // Flag to indicate whether we are inside quotes
    bool in_quote = false;

    // Process each character
    for (int i = 0; i < N; ++i) {
        if (S[i] == '"') {
            in_quote = !in_quote;
        }
        if (S[i] == ',' && !in_quote) {
            S[i] = '.';
        }
    }

    // Output the result
    cout << S << endl;
    return 0;
}
