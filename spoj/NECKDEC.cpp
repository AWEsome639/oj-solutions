#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    while (n--) {
        string s;
        cin >> s;
        int len = (int)s.size();

        // Duval algorithm: Lyndon factorization, factors are non-increasing
        vector<pair<int, int> > fac;   // (start position, block length)
        int i = 0;
        while (i < len) {
            int j = i + 1, k = i;
            while (j < len && s[k] <= s[j]) {
                if (s[k] < s[j]) k = i;
                else ++k;
                ++j;
            }
            int L = j - k;              // length of one Lyndon block
            while (i <= k) {            // emit consecutive equal copies
                fac.push_back(make_pair(i, L));
                i += L;
            }
        }

        // Merge adjacent equal factors; each merged run is one necklace
        string res;
        int p = 0;
        while (p < (int)fac.size()) {
            int L = fac[p].second;
            int q = p;
            while (q + 1 < (int)fac.size()
                   && fac[q + 1].second == L
                   && s.compare(fac[q + 1].first, L, s, fac[p].first, L) == 0) {
                ++q;
            }
            res += '(';
            res += s.substr(fac[p].first, (size_t)(q - p + 1) * L);
            res += ')';
            p = q + 1;
        }
        cout << res << '\n';
    }
    return 0;
}
