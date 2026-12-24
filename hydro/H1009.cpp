#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    vector<char> st;
    st.reserve(S.size());
    long long merges = 0;
    char prev = 0;
    bool hasPrev = false;
    for (char c : S) {
        if (hasPrev && c == prev) continue; // compress consecutive equal chars
        prev = c; hasPrev = true;
        st.push_back(c);
        while (st.size() >= 3 && st[st.size() - 3] == st.back()) {
            // pattern c d c -> c : pop d and the second c, cost +1 block
            st.pop_back();
            st.pop_back();
            ++merges;
        }
    }
    long long L = (long long)st.size();
    // residual has no c?c pattern -> 3-periodic; its strange-printer value is floor(2L/3)+1
    long long pushes = merges + (L > 0 ? (2 * L) / 3 + 1 : 0);
    long long ans = (long long)S.size() + 2 * pushes;
    cout << ans << "\n";
    return 0;
}
