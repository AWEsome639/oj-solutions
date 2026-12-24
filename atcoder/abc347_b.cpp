#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    set<string> st;
    int n = (int)S.size();
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j)
            st.insert(S.substr(i, j - i + 1));
    cout << (int)st.size() << "\n";
    return 0;
}
