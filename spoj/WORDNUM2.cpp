#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string token;
    // Read tokens until EOF
    while (cin >> token) {
        // Check if first character is alphabetic
        if (!token.empty() && isalpha(token[0])) {
            cout << "word" << endl;
        } else {
            cout << "number" << endl;
        }
    }
    return 0;
}
