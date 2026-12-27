#include <bits/stdc++.h>
using namespace std;

// For each test case, count the number of transitions in "0"+s
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        int cnt = 0;
        char prev = '0';
        for (char c : s) {
            if (c != prev) cnt++;
            prev = c;
        }
        cout << cnt << '\n';
    }
    return 0;
}
