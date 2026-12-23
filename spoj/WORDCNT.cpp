#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    string line;
    getline(cin, line);

    while (T--) {
        if (!getline(cin, line)) line.clear();

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        int n = (int)line.size();
        int i = 0;
        int best = 0;
        int run = 0;
        int prevLen = -1;

        while (i < n) {
            while (i < n && line[i] == ' ') ++i;
            if (i >= n) break;

            int j = i;
            while (j < n && line[j] != ' ') ++j;

            int len = j - i;
            if (len == prevLen) {
                ++run;
            } else {
                run = 1;
                prevLen = len;
            }

            if (run > best) best = run;
            i = j;
        }

        cout << best << '\n';
    }

    return 0;
}
