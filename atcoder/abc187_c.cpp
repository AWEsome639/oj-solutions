#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Sets to store normal and negated strings
    set<string> normal, negated;

    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        if (!s.empty() && s[0] == '!') {
            negated.insert(s.substr(1));
        } else {
            normal.insert(s);
        }
    }

    // Check for any string present in both sets
    for (const string& s : normal) {
        if (negated.count(s)) {
            cout << s << '\n';
            return 0;
        }
    }

    cout << "satisfiable\n";
    return 0;
}
