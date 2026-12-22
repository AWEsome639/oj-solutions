#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, mw=0, cw=0, m, c;
    cin >> n;
    while(n--) {
        cin >> m >> c;
        if(m>c) mw++;
        else if(c>m) cw++;
    }
    if(mw>cw) cout << "Mishka\n";
    else if(cw>mw) cout << "Chris\n";
    else cout << "Friendship is magic!^^\n";
    return 0;
}