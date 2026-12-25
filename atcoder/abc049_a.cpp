#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    char c;
    cin >> c;
    // Check if c is a vowel
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
        cout << "vowel" << endl;
    } else {
        cout << "consonant" << endl;
    }
    return 0;
}
