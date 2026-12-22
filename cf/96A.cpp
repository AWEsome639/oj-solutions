#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int cnt = 1;
    for (size_t i = 1; i < s.size(); ++i) {
        if (s[i] == s[i-1]) cnt++;
        else cnt = 1;
        if (cnt >= 7) {
            cout << "YES" << endl;
            return 0;
        }
    }
    cout << "NO" << endl;
    return 0;
}