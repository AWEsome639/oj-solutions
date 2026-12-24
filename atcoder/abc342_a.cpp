#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int cnt[26] = {0};
    for (char c : S) cnt[c - 'a']++;
    for (int i = 0; i < (int)S.size(); ++i) {
        if (cnt[S[i] - 'a'] == 1) { cout << i + 1 << "\n"; return 0; }
    }
    return 0;
}
