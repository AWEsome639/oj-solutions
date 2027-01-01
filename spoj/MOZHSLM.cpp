#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        long long cs = 0;   // number of 's' seen
        long long csm = 0;  // number of 'sm' pairs seen
        long long ans = 0;  // number of 'sms' subsequences
        for (char ch : s) {
            if (ch == 'm') {
                csm += cs;
            } else if (ch == 's') {
                ans += csm;
                ++cs;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
