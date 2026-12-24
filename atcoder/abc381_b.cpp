#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    bool ok = (S.size() % 2 == 0);
    int cnt[26] = {0};
    for (size_t i = 0; i < S.size(); ++i) {
        if (i % 2 == 1 && S[i] != S[i - 1]) ok = false;
        cnt[S[i] - 'a']++;
    }
    for (int i = 0; i < 26; ++i) if (cnt[i] != 0 && cnt[i] != 2) ok = false;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
