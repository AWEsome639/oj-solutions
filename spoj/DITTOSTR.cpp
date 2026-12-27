#include <bits/stdc++.h>
using namespace std;

// Check if a character is a lowercase vowel
bool is_lower_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

int main() {
    string s;
    cin >> s;
    for (char &c : s) {
        if (is_lower_vowel(c)) {
            c = c - 'a' + 'A'; // Convert to uppercase
        }
    }
    cout << s << endl;
    return 0;
}
