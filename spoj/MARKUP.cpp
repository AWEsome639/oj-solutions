#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    int n = (int)s.size();
    bool proc = true;
    string out;
    out.reserve(n);

    for (int i = 0; i < n; ) {
        if (proc) {
            if (s[i] == '\\') {
                if (i + 1 >= n) {
                    out.push_back('\\');
                    i++;
                    continue;
                }
                char c = s[i + 1];
                if (c == 'b' || c == 'i') {
                    i += 2;
                    continue;
                }
                if (c == '*') {
                    proc = false;
                    i += 2;
                    continue;
                }
                if (c == '\\') {
                    out.push_back('\\');
                    i += 2;
                    continue;
                }
                if (c == 's') {
                    i += 2;
                    int j = i;
                    bool hasDigit = false;
                    while (j < n && isdigit((unsigned char)s[j])) {
                        hasDigit = true;
                        j++;
                    }
                    if (j < n && s[j] == '.') {
                        j++;
                        while (j < n && isdigit((unsigned char)s[j])) {
                            hasDigit = true;
                            j++;
                        }
                    }
                    if (hasDigit) {
                        i = j;
                    }
                    continue;
                }
                // unknown command: print the char after backslash
                out.push_back(c);
                i += 2;
                continue;
            } else {
                out.push_back(s[i]);
                i++;
                continue;
            }
        } else {
            // processing off
            if (s[i] == '\\' && i + 1 < n && s[i + 1] == '*') {
                proc = true;
                i += 2;
                continue;
            } else {
                out.push_back(s[i]);
                i++;
                continue;
            }
        }
    }

    cout << out;
    return 0;
}
