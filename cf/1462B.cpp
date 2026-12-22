#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        bool found = false;
        // Try all possible ways to keep prefix and suffix to make "2020"
        // Keep first k chars, last 4-k chars
        for (int k = 0; k <= 4; ++k) {
            string pref = s.substr(0, k);
            string suff = s.substr(n - (4 - k));
            if (pref + suff == "2020") {
                found = true;
                break;
            }
        }
        cout << (found ? "YES" : "NO") << endl;
    }
    return 0;
}