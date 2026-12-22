#include <bits/stdc++.h>
using namespace std;

bool is_palindrome(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        ++l;
        --r;
    }
    return true;
}

int main() {
    string line;
    while (getline(cin, line)) {
        string norm;
        for (char c : line) {
            if (isalnum(c)) norm += tolower(c);
        }
        cout << line << " is " << (is_palindrome(norm) ? "" : "not ") << "a palindrome" << endl;
    }
    return 0;
}