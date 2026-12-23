#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int caseNo = 1;

    while (cin >> s) {
        if (s[0] == '-') {
            break;
        }

        int balance = 0;
        int operations = 0;

        for (char c : s) {
            if (c == '{') {
                ++balance;
            } else {
                if (balance > 0) {
                    --balance;
                } else {
                    // Unmatched closing brace: flip it into an opening brace.
                    ++operations;
                    ++balance;
                }
            }
        }

        // The remaining opening braces can be fixed in pairs.
        operations += balance / 2;

        cout << caseNo << ". " << operations << '\n';
        ++caseNo;
    }

    return 0;
}
