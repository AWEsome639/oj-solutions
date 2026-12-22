#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int n, c0, c1, h;
        cin >> n >> c0 >> c1 >> h;
        string s; cin >> s;
        int cnt0 = 0, cnt1 = 0;
        for (char ch : s) {
            if (ch == '0') cnt0++;
            else cnt1++;
        }
        int cost0 = min(c0, c1 + h);
        int cost1 = min(c1, c0 + h);
        cout << 1LL * cnt0 * cost0 + 1LL * cnt1 * cost1 << endl;
    }
    return 0;
}