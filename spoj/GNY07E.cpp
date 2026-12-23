#include <bits/stdc++.h>
using namespace std;

// Flipping Burned Pancakes
// Work from the largest pancake down to the smallest.
// Each pancake needs at most 3 flips, the last one at most 1,
// so the total never exceeds 3*n - 2.
int main() {
    int T;
    if (!(cin >> T)) return 0;

    for (int tc = 1; tc <= T; ++tc) {
        int m;
        cin >> m;

        vector<int> sizeAt(m);
        vector<char> sideAt(m); // '+' means burned side down, '-' means burned side up

        for (int i = 0; i < m; ++i) {
            string token;
            cin >> token;
            // The sign character may be an ASCII plus/minus or a unicode dash,
            // only '+' means burned side down, everything else is '-'.
            sideAt[i] = (token[0] == '+') ? '+' : '-';

            int value = 0;
            for (size_t j = 0; j < token.size(); ++j) {
                char c = token[j];
                if (c >= '0' && c <= '9') value = value * 10 + (c - '0');
            }
            sizeAt[i] = value;
        }

        vector<int> flips;

        for (int target = m; target >= 1; --target) {
            int pos = -1;
            for (int i = 0; i < target; ++i) {
                if (sizeAt[i] == target) { pos = i; break; }
            }

            // Already in its final place with burned side down.
            if (pos == target - 1 && sideAt[pos] == '+') continue;

            // Bring the target pancake to the top.
            if (pos != 0) {
                reverse(sizeAt.begin(), sizeAt.begin() + pos + 1);
                reverse(sideAt.begin(), sideAt.begin() + pos + 1);
                for (int i = 0; i <= pos; ++i)
                    sideAt[i] = (sideAt[i] == '+') ? '-' : '+';
                flips.push_back(pos + 1);
            }

            // Now the target is on top. Make its burned side face up,
            // so that one more flip puts it down in the correct orientation.
            if (sideAt[0] == '+') {
                sideAt[0] = '-';
                flips.push_back(1);
            }

            // Move the target into its final position.
            reverse(sizeAt.begin(), sizeAt.begin() + target);
            reverse(sideAt.begin(), sideAt.begin() + target);
            for (int i = 0; i < target; ++i)
                sideAt[i] = (sideAt[i] == '+') ? '-' : '+';
            flips.push_back(target);
        }

        cout << tc << " " << flips.size();
        for (size_t i = 0; i < flips.size(); ++i) cout << " " << flips[i];
        cout << "\n";
    }

    return 0;
}
