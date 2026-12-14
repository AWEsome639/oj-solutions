#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s1, s2;
    if (!(cin >> s1)) return 0;
    cin >> s2;

    int n = (int)s1.size();
    int m = (int)s2.size();

    // Prefix function (KMP failure function) of s2.
    // pi[i] = length of the longest proper border of s2[0..i].
    vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s2[i] != s2[j]) j = pi[j - 1];
        if (s2[i] == s2[j]) ++j;
        pi[i] = j;
    }

    string out;
    // Match s2 against s1, report every 1-based starting position.
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && s1[i] != s2[j]) j = pi[j - 1];
        if (s1[i] == s2[j]) ++j;
        if (j == m) {
            out += to_string(i - m + 2);
            out += '\n';
            j = pi[j - 1];
        }
    }

    // The last line: longest border length for every prefix of s2.
    for (int i = 0; i < m; ++i) {
        out += to_string(pi[i]);
        out += (i + 1 == m) ? '\n' : ' ';
    }

    fputs(out.c_str(), stdout);
    return 0;
}
