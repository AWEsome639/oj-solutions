#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    getline(cin, s);
    int K;
    cin >> K;
    int n = s.size();
    int l = 0, cnt = 0, ans = 0;
    for (int r = 0; r < n; ++r) {
        if (s[r] == ',') cnt++;
        while (cnt > K) {
            if (s[l] == ',') cnt--;
            l++;
        }
        ans = max(ans, r - l + 1);
    }
    cout << ans << endl;
    return 0;
}