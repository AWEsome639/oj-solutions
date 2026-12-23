#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    while (cin >> a >> b) {
        if (a == "*" && b == "*") break;

        // Skip leading zeroes, but keep at least one digit.
        size_t i = 0, j = 0;
        while (i + 1 < a.size() && a[i] == '0') ++i;
        while (j + 1 < b.size() && b[j] == '0') ++j;

        size_t lenA = a.size() - i;
        size_t lenB = b.size() - j;

        char ans;
        if (lenA != lenB) {
            ans = (lenA < lenB) ? '<' : '>';
        } else {
            ans = '=';
            for (size_t k = 0; k < lenA; ++k) {
                char ca = a[i + k];
                char cb = b[j + k];
                if (ca != cb) {
                    // ASCII order matches base-17 digit order: 0-9 then A-G.
                    ans = (ca < cb) ? '<' : '>';
                    break;
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
