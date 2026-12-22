#include <bits/stdc++.h>
using namespace std;
int main() {
    string layout = "qwertyuiopasdfghjkl;zxcvbnm,./";
    char dir;
    string s;
    cin >> dir >> s;
    for(char &c : s) {
        size_t pos = layout.find(c);
        if(dir=='R') cout << layout[pos-1];
        else cout << layout[pos+1];
    }
    return 0;
}