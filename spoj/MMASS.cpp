#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;

    // Stack holds partial mass sums of the current nesting level.
    vector<int> st;
    st.push_back(0);

    int n = (int)s.size();
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(') {
            // Enter a new group: start a fresh level.
            st.push_back(0);
        } else if (c == ')') {
            // Close the group, apply its trailing multiplier (2..9) and merge up.
            int inner = st.back();
            st.pop_back();
            int mult = 1;
            if (i + 1 < n && s[i + 1] >= '2' && s[i + 1] <= '9') {
                mult = s[i + 1] - '0';
                i++;
            }
            st.back() += inner * mult;
        } else {
            // Atom letter: H = 1, C = 12, O = 16.
            int mass = 16;
            if (c == 'H') mass = 1;
            else if (c == 'C') mass = 12;

            int mult = 1;
            if (i + 1 < n && s[i + 1] >= '2' && s[i + 1] <= '9') {
                mult = s[i + 1] - '0';
                i++;
            }
            st.back() += mass * mult;
        }
    }

    // The whole formula is the bottom level.
    cout << st.back() << "\n";
    return 0;
}
