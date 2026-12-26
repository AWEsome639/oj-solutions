#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;

    stack<char> st;
    bool ok = true;

    for (char c : S) {
        if (c == '(' || c == '[' || c == '<') {
            st.push(c);
        } else {
            if (st.empty()) {
                ok = false;
                break;
            }
            char top = st.top();
            st.pop();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '>' && top != '<')) {
                ok = false;
                break;
            }
        }
    }

    if (!st.empty()) ok = false;

    cout << (ok ? "Yes" : "No") << '\n';
    return 0;
}
