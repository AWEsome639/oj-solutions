#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, ans = 0, cnt = 0;
    string s;
    cin >> n >> s;
    for (char c : s) {
        if (c == 'x') {
            cnt++;
            if (cnt >= 3) ans++;
        } else {
            cnt = 0;
        }
    }
    cout << ans << endl;
    return 0;
}