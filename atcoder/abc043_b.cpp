#include <bits/stdc++.h>
// Simple keyboard simulator: 0, 1, B (backspace)
using namespace std;

int main() {
    string s;
    cin >> s;
    string res;
    for(char c : s) {
        if(c == '0' || c == '1') {
            res.push_back(c);
        } else if(c == 'B') {
            if(!res.empty()) res.pop_back();
        }
    }
    cout << res << endl;
    return 0;
}
