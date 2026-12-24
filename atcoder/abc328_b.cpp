#include <bits/stdc++.h>
using namespace std;
static bool sameAllDigits(const string& s) {
    for (char c : s) if (c != s[0]) return false;
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    int ans = 0;
    for (int i = 1; i <= N; ++i) {
        int D; cin >> D;
        for (int j = 1; j <= D; ++j) {
            string t = to_string(i) + to_string(j);
            if (sameAllDigits(t)) ++ans;
        }
    }
    cout << ans << "\n";
    return 0;
}
