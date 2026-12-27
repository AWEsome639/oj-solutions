#include <bits/stdc++.h>
using namespace std;

// Read integers until EOF, reverse their decimal digits, print as integer
int main() {
    string s;
    while (cin >> s) {
        reverse(s.begin(), s.end());
        // Remove leading zeros
        size_t pos = s.find_first_not_of('0');
        if (pos == string::npos) {
            cout << 0 << endl;
        } else {
            cout << s.substr(pos) << endl;
        }
    }
    return 0;
}
