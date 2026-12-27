#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int r1 = -1, c1 = -1, r2 = -1, c2 = -1;
        for (int i = 0; i < 8; ++i) {
            string s;
            cin >> s;
            for (int j = 0; j < (int)s.size(); ++j) {
                if (s[j] == 'B') {
                    if (r1 == -1) {
                        r1 = i;
                        c1 = j;
                    } else if (r2 == -1) {
                        r2 = i;
                        c2 = j;
                    }
                }
            }
        }

        if (r1 == -1 || r2 == -1) {
            // Should not happen according to the statement.
            cout << "No" << '\n';
            continue;
        }

        int dr = abs(r1 - r2);
        int dc = abs(c1 - c2);
        cout << (dr == dc ? "Yes" : "No") << '\n';
    }

    return 0;
}
