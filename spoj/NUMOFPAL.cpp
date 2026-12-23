#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    if (!(cin >> s)) return 0;

    int n = (int)s.size();
    // ok[i][j] = 1 if s[i..j] is a palindrome
    vector<vector<char>> ok(n, vector<char>(n, 0));

    for (int i = 0; i < n; i++) ok[i][i] = 1;

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j] && (len == 2 || ok[i + 1][j - 1])) {
                ok[i][j] = 1;
            }
        }
    }

    long long cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++)
            if (ok[i][j]) cnt++;

    cout << cnt << "\n";
    return 0;
}
