#include <bits/stdc++.h>
using namespace std;

string normalize(const string &s) {
    string st;
    st.reserve(s.size());
    for (char c : s) {
        st.push_back(c);
        int n = (int)st.size();
        if (n >= 4 && st[n-4] == '(' && st[n-3] == 'x' && st[n-2] == 'x' && st[n-1] == ')') {
            st.resize(n - 4);
            st.push_back('x');
            st.push_back('x');
        }
    }
    return st;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string A, B;
        cin >> A >> B;
        cout << (normalize(A) == normalize(B) ? "Yes\n" : "No\n");
    }
    return 0;
}
