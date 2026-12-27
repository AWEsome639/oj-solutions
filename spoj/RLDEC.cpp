#include <bits/stdc++.h>
using namespace std;

// Run Length Decoding as per problem statement
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    string line;
    cin >> T;
    getline(cin, line);

    for (int tc = 0; tc < T; ++tc) {
        getline(cin, line);
        // Remove trailing '\r' if present (for Windows line endings)
        if (!line.empty() && line.back() == '\r') line.pop_back();

        string res;
        size_t i = 0, n = line.size();
        bool literal = false;
        while (i < n) {
            if (!literal) {
                if (line[i] >= '2' && line[i] <= '9') {
                    // Run: digit d, then char c
                    int cnt = line[i] - '0';
                    ++i;
                    if (i < n) {
                        char c = line[i];
                        res.append(cnt, c);
                        ++i;
                    }
                } else if (line[i] == '1') {
                    // Enter literal mode
                    ++i;
                    literal = true;
                } else {
                    // Should not happen in valid input, but skip
                    ++i;
                }
            } else {
                // Inside literal mode
                while (i < n) {
                    if (line[i] == '1') {
                        if (i + 1 < n && line[i + 1] == '1') {
                            // Escaped '1'
                            res.push_back('1');
                            i += 2;
                        } else {
                            // End of literal
                            ++i;
                            literal = false;
                            break;
                        }
                    } else {
                        res.push_back(line[i]);
                        ++i;
                    }
                }
                // If we reach end of line while still in literal, treat as terminated
                if (i >= n) literal = false;
            }
        }
        cout << res << '\n';
    }
    return 0;
}
