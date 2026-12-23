#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s, t;
        cin >> s >> t;
        int ms[26] = {}, mt[26] = {};
        auto scan = [](const string &x, int arr[26]) {
            int n = (int)x.size();
            for (int i = 0; i < n; ) {
                int j = i;
                while (j < n && x[j] == x[i]) ++j;
                int c = x[i] - 'a';
                arr[c] = max(arr[c], j - i);
                i = j;
            }
        };
        scan(s, ms);
        scan(t, mt);
        int ans = 1;
        for (int c = 0; c < 26; ++c) ans = max(ans, ms[c] + mt[c]);
        cout << ans << '\n';
    }
    return 0;
}
