#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        // cnt stores the number of available keys for each type (0-25 for 'a'-'z')
        int cnt[26] = {0};
        int res = 0;

        // Process the string: odd indices are keys, even indices are doors
        for (int i = 0; i < 2 * n - 2; ++i) {
            if (i % 2 == 0) {
                // Key in room (i/2 + 1)
                cnt[s[i] - 'a']++;
            } else {
                // Door between room (i/2 + 1) and (i/2 + 2)
                int idx = s[i] - 'A';
                if (cnt[idx] > 0) {
                    cnt[idx]--;
                } else {
                    res++;
                }
            }
        }
        cout << res << '\n';
    }
    return 0;
}
