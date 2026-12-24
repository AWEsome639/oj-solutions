#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string suits = "HDCS";
    string ranks = "A23456789TJQK";
    set<string> seen;
    bool ok = true;
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        if (suits.find(s[0]) == string::npos) ok = false;
        if (ranks.find(s[1]) == string::npos) ok = false;
        if (seen.count(s)) ok = false;
        seen.insert(s);
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
