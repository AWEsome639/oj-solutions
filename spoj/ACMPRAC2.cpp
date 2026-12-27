#include <bits/stdc++.h>
// ACMPRAC2 - maximum food in m meals
// For each test case, find runs of identical chars, take largest m runs

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;
    while (T--) {
        int m;
        std::string s;
        std::cin >> m >> s;

        std::vector<int> runs;
        int n = s.size();
        int i = 0;
        while (i < n) {
            int j = i;
            while (j < n && s[j] == s[i]) ++j;
            runs.push_back(j - i);
            i = j;
        }

        std::sort(runs.rbegin(), runs.rend());
        int ans = 0;
        for (int k = 0; k < std::min(m, (int)runs.size()); ++k) {
            ans += runs[k];
        }
        std::cout << ans << '\n';
    }
    return 0;
}
