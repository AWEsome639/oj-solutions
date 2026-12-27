#include <bits/stdc++.h>
using namespace std;

// Street Parade problem solution
int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        stack<int> st;
        int target = 1, idx = 0;
        while (idx < n) {
            st.push(a[idx++]);
            while (!st.empty() && st.top() == target) {
                st.pop();
                ++target;
            }
        }
        if (target == n + 1) cout << "yes\n";
        else cout << "no\n";
    }
    return 0;
}
