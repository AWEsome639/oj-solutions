#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int freq[26] = {0};
    for (char c : S) freq[c - 'a']++;
    int best = 0, bi = 0;
    for (int i = 0; i < 26; ++i) if (freq[i] > best) { best = freq[i]; bi = i; }
    cout << char('a' + bi) << "\n";
    return 0;
}
