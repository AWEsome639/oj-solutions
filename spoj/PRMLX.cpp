#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<unsigned __int128> fact(31);
    fact[0] = 1;
    for (int i = 1; i <= 30; ++i) fact[i] = fact[i-1] * (unsigned __int128)i;

    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "#") break;

        if (line.empty()) {
            cout << setw(10) << 1 << "\n";
            continue;
        }

        int n = (int)line.size();
        vector<int> cnt(26, 0);
        for (char ch : line) cnt[ch - 'a']++;

        unsigned __int128 rank = 1;
        for (int i = 0; i < n; ++i) {
            int c = line[i] - 'a';
            int rem = n - i - 1;
            for (int ch = 0; ch < c; ++ch) {
                if (cnt[ch] == 0) continue;
                cnt[ch]--;
                unsigned __int128 denom = 1;
                for (int k = 0; k < 26; ++k) denom *= fact[cnt[k]];
                unsigned __int128 ways = fact[rem] / denom;
                rank += ways;
                cnt[ch]++;
            }
            cnt[c]--;
        }

        unsigned long long ans = (unsigned long long)rank;
        cout << setw(10) << ans << "\n";
    }

    return 0;
}
