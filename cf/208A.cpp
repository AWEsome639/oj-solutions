#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    string res;
    for (size_t i = 0; i < s.length();) {
        if (i+2 < s.length() && s[i]=='W' && s[i+1]=='U' && s[i+2]=='B') {
            if (!res.empty() && res.back() != ' ')
                res += ' ';
            i += 3;
        } else {
            res += s[i++];
        }
    }
    // Trim leading and trailing spaces
    size_t start = res.find_first_not_of(' ');
    size_t end = res.find_last_not_of(' ');
    if (start == string::npos) {
        cout << endl;
        return 0;
    }
    res = res.substr(start, end-start+1);
    // Collapse multiple spaces (just in case)
    string out;
    for (size_t i = 0; i < res.length(); ++i) {
        if (res[i] != ' ' || (i > 0 && res[i-1] != ' '))
            out += res[i];
    }
    cout << out << endl;
    return 0;
}