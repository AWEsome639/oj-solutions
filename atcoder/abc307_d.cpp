#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    string res;
    vector<int> opens;
    res.reserve(N);
    for (char c : S) {
        if (c == '(') {
            opens.push_back((int)res.size());
            res.push_back(c);
        } else if (c == ')') {
            if (opens.empty()) {
                res.push_back(c);
            } else {
                int pos = opens.back();
                opens.pop_back();
                res.resize(pos);  // erase the matching '(' and everything after it
            }
        } else {
            res.push_back(c);
        }
    }
    cout << res << '\n';
    return 0;
}
