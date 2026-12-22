#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    vector<string> ans;
    while(T--) {
        string s;
        cin >> s;
        int lo = 0, hi = 0;
        bool ok = true;
        for(char c : s) {
            if(c == '(') {
                lo++;
                hi++;
            }
            else if(c == ')') {
                lo = max(0, lo-1);
                hi--;
            }
            else { // '?'
                lo = max(0, lo-1);
                hi++;
            }
            if(hi < 0) {
                ok = false;
                break;
            }
        }
        if(ok && lo == 0 && s.size() % 2 == 0) ans.push_back("yes");
        else ans.push_back("no");
    }
    for(auto& x : ans) cout << x << '\n';
    return 0;
}