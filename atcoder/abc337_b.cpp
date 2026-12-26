#include <bits/stdc++.h>
using namespace std;

// Check if the string S is an Extended ABC string
int main() {
    string S;
    cin >> S;
    int n = S.size();
    int i = 0;

    // Count A's at the start
    while (i < n && S[i] == 'A') ++i;
    // Count B's after A's
    int j = i;
    while (j < n && S[j] == 'B') ++j;
    // Count C's after B's
    int k = j;
    while (k < n && S[k] == 'C') ++k;

    // If we have consumed the whole string, it's valid
    if (k == n) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
