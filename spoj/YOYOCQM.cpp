#include <bits/stdc++.h>
using namespace std;

// Shortest string that is NOT a substring of the song; ties -> lexicographically smallest.
// Alphabet A-Z. Missing length is at most 3 for n <= 1e4 (26^3 > n-2).

static string solve(const string& s) {
    int n = (int)s.size();
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = s[i] - 'A';

    // length 1
    bool h1[26] = {};
    for (int i = 0; i < n; ++i) h1[a[i]] = true;
    for (int c = 0; c < 26; ++c)
        if (!h1[c]) return string(1, (char)('A' + c));

    // length 2
    bool h2[26][26] = {};
    for (int i = 0; i + 1 < n; ++i) h2[a[i]][a[i + 1]] = true;
    for (int x = 0; x < 26; ++x)
        for (int y = 0; y < 26; ++y)
            if (!h2[x][y]) return string(1, (char)('A' + x)) + (char)('A' + y);

    // length 3
    bool h3[26][26][26] = {};
    for (int i = 0; i + 2 < n; ++i) h3[a[i]][a[i + 1]][a[i + 2]] = true;
    for (int x = 0; x < 26; ++x)
        for (int y = 0; y < 26; ++y)
            for (int z = 0; z < 26; ++z)
                if (!h3[x][y][z]) return string(1, (char)('A' + x)) + (char)('A' + y) + (char)('A' + z);

    return "";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        // strip possible trailing carriage return
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        cout << solve(line) << '\n';
    }
    return 0;
}
