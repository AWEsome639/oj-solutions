#include <bits/stdc++.h>
using namespace std;

bool is_vowel(char c) {
    return c=='a' || c=='e' || c=='i' || c=='o' || c=='u';
}

int main() {
    string s;
    cin >> s;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (!is_vowel(c) && c != 'n') {
            if (i+1 == s.size() || !is_vowel(s[i+1])) {
                cout << "NO\n";
                return 0;
            }
        }
    }
    cout << "YES\n";
    return 0;
}