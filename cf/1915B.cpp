#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while(t--) {
        vector<string> s(3);
        for(int i=0;i<3;i++) cin >> s[i];
        string all = "ABC";
        int eta = -1;
        for(int i=0;i<3;i++) {
            if(s[i].find('?')!=string::npos) {
                eta = i;
                break;
            }
        }
        set<char> st;
        for(int j=0;j<3;j++)
            if(s[eta][j]!='?') st.insert(s[eta][j]);
        for(char c: all)
            if(!st.count(c)) {
                cout << c << "\n";
                break;
            }
    }
    return 0;
}