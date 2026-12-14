#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    string s;
    cin >> s;
    int len = (n > 0) ? n : (int)s.size();
    bool ok = true;
    for (int i = 0; i < len / 2; i++) {
        if (s[i] != s[len - 1 - i]) { ok = false; break; }
    }
    cout << (ok ? "TAK" : "NIE") << "\n";
    return 0;
}
// Time: O(len), Memory: O(len)
