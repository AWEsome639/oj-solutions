#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    bool all_upper = true, rest_upper = true;
    if (!isupper(s[0])) all_upper = false;
    for (int i = 1; i < n; ++i) {
        if (!isupper(s[i])) {
            all_upper = false;
            rest_upper = false;
            break;
        }
    }
    if (!all_upper) {
        if (islower(s[0])) {
            for (int i = 1; i < n; ++i) {
                if (!isupper(s[i])) {
                    rest_upper = false;
                    break;
                }
            }
        } else {
            rest_upper = false;
        }
    }
    if (all_upper || rest_upper) {
        for (char &c : s) {
            if (islower(c)) c = toupper(c);
            else c = tolower(c);
        }
    }
    cout << s << endl;
    return 0;
}