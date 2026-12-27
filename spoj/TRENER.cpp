#include <bits/stdc++.h>
using namespace std;

// TRENER - Basketball team
int main() {
    int n;
    cin >> n;
    int cnt[26] = {0}; // count for 'a'..'z'
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        cnt[s[0] - 'a']++;
    }
    string res;
    for (int i = 0; i < 26; ++i) {
        if (cnt[i] >= 5) res += char('a' + i);
    }
    if (res.empty()) cout << "PREDAJA\n";
    else cout << res << '\n';
    return 0;
}
