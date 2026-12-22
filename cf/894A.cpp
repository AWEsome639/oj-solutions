#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n = s.size(), ans = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'A') {
            int left = 0, right = 0;
            for (int j = 0; j < i; ++j)
                if (s[j] == 'Q') left++;
            for (int j = i + 1; j < n; ++j)
                if (s[j] == 'Q') right++;
            ans += left * right;
        }
    }
    cout << ans << endl;
}