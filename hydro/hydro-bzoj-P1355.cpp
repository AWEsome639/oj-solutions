#include <bits/stdc++.h>
using namespace std;

// KMP prefix function
// pi[i]: length of the longest proper prefix which is also suffix for s[0..i]
vector<int> compute_prefix(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    vector<int> pi = compute_prefix(s);

    // The minimal period length is n - pi[n-1]
    int period = n - pi[n-1];
    cout << period << '\n';

    return 0;
}
