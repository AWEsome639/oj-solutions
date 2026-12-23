#include <bits/stdc++.h>
using namespace std;

// Function to check if a string is a valid bracket sequence
bool isValid(const string &s) {
    stack<char> stk;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            stk.push(c); // Push opening brackets onto the stack
        } else {
            if (stk.empty()) return false; // No matching opening bracket
            char top = stk.top();
            if ((c == ')' && top == '(') || 
                (c == ']' && top == '[') || 
                (c == '}' && top == '{')) {
                stk.pop(); // Pop matching opening bracket
            } else {
                return false; // Mismatched bracket
            }
        }
    }
    return stk.empty(); // Stack should be empty if valid
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if (isValid(s)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
