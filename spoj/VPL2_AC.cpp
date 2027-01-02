#include <iostream>
#include <string>
#include <cstdlib>
#include <algorithm>
#include <cctype>
using namespace std;

static int colorVal(char c) {
    switch (c) {
        case 'G': return 0;
        case 'R': return 1;
        case 'Y': return 2;
        case 'B': return 3;
        case 'O': return 4;
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore();

    for (int t = 1; t <= T; ++t) {
        string line;
        getline(cin, line);

        size_t i = 0;
        while (i < line.size() && isspace((unsigned char)line[i])) ++i;
        size_t j = i;
        while (j < line.size() && !isspace((unsigned char)line[j])) ++j;
        long long C = stoll(line.substr(i, j - i));

        string S;
        for (size_t k = j; k < line.size(); ++k) {
            if (!isspace((unsigned char)line[k])) S.push_back(line[k]);
        }

        int n = (int)S.size();
        int ans = 0, l = 0;
        long long cost = 0;

        for (int r = 0; r < n; ++r) {
            if (r > l) {
                cost += abs(colorVal(S[r]) - colorVal(S[r - 1]));
            }
            while (cost > C && l < r) {
                cost -= abs(colorVal(S[l + 1]) - colorVal(S[l]));
                ++l;
            }
            ans = max(ans, r - l + 1);
        }

        cout << "Scenario #" << t << ": " << ans << "\n";
    }
    return 0;
}
