#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    string res;
    res.reserve(S.size() + 1);
    for (char c : S) {
        if (c == 'A' && !res.empty() && res.back() == 'W') {
            int k = 0;
            while (!res.empty() && res.back() == 'W') { res.pop_back(); ++k; }
            res.push_back('A');
            res.append(k, 'C');
        } else {
            res.push_back(c);
        }
    }
    cout << res << "\n";
    return 0;
}
