#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int ans = 0;
    for (int i = 1; i <= 12; ++i) {
        string s;
        if (!(cin >> s)) return 0;
        if ((int)s.size() == i) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
