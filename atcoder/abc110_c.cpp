#include <bits/stdc++.h>
using namespace std;

// Check if S can be transformed to T by any number of global swaps of two distinct letters
int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();

    // Mapping from S's chars to T's chars
    vector<int> map_s2t(26, -1);
    vector<int> map_t2s(26, -1);

    for (int i = 0; i < n; ++i) {
        int cs = S[i] - 'a';
        int ct = T[i] - 'a';
        if (map_s2t[cs] == -1) map_s2t[cs] = ct;
        else if (map_s2t[cs] != ct) {
            // S's char maps to two different T's chars: impossible
            cout << "No\n";
            return 0;
        }
        if (map_t2s[ct] == -1) map_t2s[ct] = cs;
        else if (map_t2s[ct] != cs) {
            // T's char maps to two different S's chars: impossible
            cout << "No\n";
            return 0;
        }
    }

    // Now, check if the mapping can be realized by swaps
    // That is, the mapping is a permutation of the used letters
    // If there are cycles of length > 1, we need to be able to swap letters
    // But if the mapping is not a bijection on the used letters, it's impossible

    // Count number of used letters in S and T
    set<int> used_s, used_t;
    for (int i = 0; i < 26; ++i) {
        if (map_s2t[i] != -1) used_s.insert(i);
        if (map_t2s[i] != -1) used_t.insert(i);
    }
    if (used_s.size() != used_t.size()) {
        cout << "No\n";
        return 0;
    }

    // If the number of used letters is 26, and there is at least one cycle of length > 2,
    // then we cannot realize the mapping, because we cannot swap more than two letters at once,
    // and with all 26 letters used, we cannot "free up" a letter to help with swaps.
    // But in this problem, as long as the mapping is a bijection, it's always possible.

    cout << "Yes\n";
    return 0;
}
