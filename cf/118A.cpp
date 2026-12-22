#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, res;
    cin >> s;
    string vowels = "aoyeuiAOYEUI";
    for (char c : s) {
        if (vowels.find(c) == string::npos) {
            res += '.';
            res += tolower(c);
        }
    }
    cout << res << endl;
    return 0;
}