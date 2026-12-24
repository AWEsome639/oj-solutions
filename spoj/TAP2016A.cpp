#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (getline(cin, s)) {
        while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
        if (s.empty()) continue;
        bool has = (s.find('i') != string::npos);
        cout << (has ? 'N' : 'S') << "\n";
    }
    return 0;
}
