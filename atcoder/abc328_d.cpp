#include <bits/stdc++.h>
using namespace std;

// Remove all leftmost "ABC" substrings iteratively
int main() {
    string S;
    cin >> S;
    vector<char> stk; // stack to build the result

    for (char c : S) {
        stk.push_back(c);
        // Check if the top 3 chars are 'A','B','C'
        int n = stk.size();
        if (n >= 3 && stk[n-3] == 'A' && stk[n-2] == 'B' && stk[n-1] == 'C') {
            // Remove "ABC"
            stk.pop_back();
            stk.pop_back();
            stk.pop_back();
        }
    }

    // Output the result
    for (char c : stk) cout << c;
    cout << '\n';
    return 0;
}
