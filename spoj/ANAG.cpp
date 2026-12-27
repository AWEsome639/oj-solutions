#include <bits/stdc++.h>
using namespace std;

// Function to check if two strings are anagrams
bool is_anagram(const string& s1, const string& s2) {
    // If lengths differ, cannot be anagrams
    if (s1.size() != s2.size()) return false;
    // Count frequency of each letter for both strings
    int cnt1[26] = {0}, cnt2[26] = {0};
    for (char c : s1) cnt1[c - 'a']++;
    for (char c : s2) cnt2[c - 'a']++;
    // Compare frequency arrays
    for (int i = 0; i < 26; ++i)
        if (cnt1[i] != cnt2[i]) return false;
    return true;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s1, s2;
        cin >> s1 >> s2;
        if (is_anagram(s1, s2))
            cout << "YES\n";
        else
            cout << "NO\n";
    }
    return 0;
}
