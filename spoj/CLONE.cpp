#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        if (!(cin >> n >> m)) break;
        if (n == 0 && m == 0) break;

        vector<string> dna(n);
        for (int i = 0; i < n; ++i) cin >> dna[i];

        sort(dna.begin(), dna.end());

        // cnt[k] = number of distinct sequences appearing exactly k times
        vector<int> cnt(n + 1, 0);
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && dna[j] == dna[i]) ++j;
            ++cnt[j - i];
            i = j;
        }

        string out;
        for (int k = 1; k <= n; ++k) {
            out += to_string(cnt[k]);
            out += '\n';
        }
        cout << out;
    }

    return 0;
}
