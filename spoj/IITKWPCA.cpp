#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string line;
    getline(cin, line);
    while (T--) {
        getline(cin, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        istringstream iss(line);
        string w;
        unordered_set<string> st;
        while (iss >> w) {
            reverse(w.begin(), w.end());
            st.insert(w);
        }
        cout << st.size() << '\n';
    }
    return 0;
}
