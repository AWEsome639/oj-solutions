#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s)) return 0;
    cin >> t;

    int n = (int)s.size();
    int m = (int)t.size();

    // Build the prefix function for pattern t.
    vector<int> fail(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = fail[i - 1];
        while (j > 0 && t[i] != t[j]) j = fail[j - 1];
        if (t[i] == t[j]) ++j;
        fail[i] = j;
    }

    // Stack of remaining characters and KMP matched lengths.
    string st;
    st.reserve(n);
    vector<int> state;
    state.reserve(n + 1);
    state.push_back(0);

    for (char c : s) {
        int j = state.back();
        while (j > 0 && c != t[j]) j = fail[j - 1];
        if (c == t[j]) ++j;

        st.push_back(c);
        state.push_back(j);

        // Remove the occurrence that just became complete.
        if (j == m) {
            st.resize(st.size() - m);
            state.resize(state.size() - m);
        }
    }

    cout << st << '\n';
    return 0;
}
