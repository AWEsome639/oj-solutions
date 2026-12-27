#include <bits/stdc++.h>
using namespace std;

// Check if the character is an opening bracket
bool is_open(char c) {
    return c == '(' || c == '[' || c == '{';
}

// Check if the character is a closing bracket
bool is_close(char c) {
    return c == ')' || c == ']' || c == '}';
}

// Check if opening and closing brackets match
bool match(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s;
        cin >> s;
        stack<char> stk;
        bool valid = true;
        for (char c : s) {
            if (is_open(c)) {
                stk.push(c);
            } else if (is_close(c)) {
                if (stk.empty() || !match(stk.top(), c)) {
                    valid = false;
                    break;
                }
                stk.pop();
            }
            // Ignore any non-bracket characters (if any)
        }
        if (!stk.empty()) valid = false;
        cout << (valid ? ":)" : ":(") << endl;
    }
    return 0;
}
