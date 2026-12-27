#include <bits/stdc++.h>
using namespace std;

// Function to check if a character is a vowel (case-insensitive)
bool is_vowel(char c) {
    // Convert to lowercase
    c = tolower(c);
    // Check if c is one of the vowels
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
}

int main() {
    string s;
    cin >> s;
    int count = 0;
    for (char c : s) {
        if (is_vowel(c)) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
