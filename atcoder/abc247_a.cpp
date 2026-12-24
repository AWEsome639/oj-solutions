#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S; // Read input string

    string res = "0000"; // Initialize result string

    // For positions 1 to 3, move person from left neighbor
    for (int i = 1; i < 4; ++i) {
        res[i] = S[i-1];
    }

    // Output the result
    cout << res << endl;
    return 0;
}
