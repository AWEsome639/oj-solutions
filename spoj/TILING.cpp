#include <bits/stdc++.h>
using namespace std;

vector<int> prefix_function(const vector<string>& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> prefix_function_str(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

int gcd_int(int a, int b) {
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

int lcm_int(int a, int b) {
    return a / gcd_int(a, b) * b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<string> board(n);
        for (int i = 0; i < n; ++i) cin >> board[i];

        // vertical period
        vector<int> pi_rows = prefix_function(board);
        int pv = n - pi_rows[n-1];
        int h = (n % pv == 0) ? pv : n;

        // horizontal period: lcm over rows
        int w = 1;
        for (int i = 0; i < n; ++i) {
            vector<int> pi_col = prefix_function_str(board[i]);
            int pc = m - pi_col[m-1];
            int q = (m % pc == 0) ? pc : m;
            w = lcm_int(w, q);
        }

        cout << h * w << '\n';
    }
    return 0;
}
