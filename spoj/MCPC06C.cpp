#include <bits/stdc++.h>
using namespace std;

// Check if the string s is surprising
bool is_surprising(const string& s) {
    int n = s.size();
    for (int D = 1; D < n; ++D) {
        set<pair<char, char>> seen;
        for (int i = 0; i + D < n; ++i) {
            pair<char, char> p = make_pair(s[i], s[i + D]);
            if (seen.count(p)) {
                return false;
            }
            seen.insert(p);
        }
    }
    return true;
}

int main() {
    string s;
    while (cin >> s) {
        if (s == "*") break;
        cout << s << " is ";
        if (!is_surprising(s)) {
            cout << "NOT ";
        }
        cout << "surprising." << endl;
    }
    return 0;
}
