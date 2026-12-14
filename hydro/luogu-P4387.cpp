#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;

    while (q--) {
        int n;
        cin >> n;

        vector<int> pushed(n), popped(n);
        for (int i = 0; i < n; ++i) cin >> pushed[i];
        for (int i = 0; i < n; ++i) cin >> popped[i];

        stack<int> st;
        int j = 0;
        bool ok = true;

        for (int i = 0; i < n; ++i) {
            st.push(pushed[i]);

            while (!st.empty() && j < n && st.top() == popped[j]) {
                st.pop();
                ++j;
            }
        }

        if (j == n && st.empty()) cout << "Yes\n";
        else cout << "No\n";
    }

    return 0;
}
