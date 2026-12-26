#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string target = "atcoder";
    int n = s.size();
    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (s[j] == target[i]) {
                for (int k = j; k > i; k--) {
                    swap(s[k], s[k - 1]);
                    ans++;
                }
                break;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
