#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    set<string> valid = {"ACE", "BDF", "CEG", "DFA", "EGB", "FAC", "GBD"};
    cout << (valid.count(S) ? "Yes" : "No") << "\n";
    return 0;
}
