#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int min_diff = INT_MAX;
    // Loop through all possible substrings of length 3
    for (size_t i = 0; i + 2 < S.size(); ++i) {
        // Extract substring of length 3
        string sub = S.substr(i, 3);
        // Convert to integer
        int num = (sub[0] - '0') * 100 + (sub[1] - '0') * 10 + (sub[2] - '0');
        // Update minimum difference
        min_diff = min(min_diff, abs(num - 753));
    }
    cout << min_diff << endl;
    return 0;
}
