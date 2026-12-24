#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    // Reverse the string
    reverse(S.begin(), S.end());
    // For each character, map to its rotated counterpart
    for (char &c : S) {
        if (c == '6') c = '9';
        else if (c == '9') c = '6';
        // '0', '1', '8' remain unchanged
    }
    cout << S << endl;
    return 0;
}
