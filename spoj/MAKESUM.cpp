// MAKESUM - reconstruct numbers from pairwise sums (lexicographically smallest)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    while (cin >> m) {
        vector<int> sums(m);
        for (int i = 0; i < m; i++) cin >> sums[i];

        int n = 1;
        while (n * (n - 1) / 2 < m) n++;
        if (n * (n - 1) / 2 != m) continue;

        int s0 = *min_element(sums.begin(), sums.end());
        vector<int> answer;

        for (int x1 = 1; x1 <= s0 / 2; x1++) {
            int x2 = s0 - x1;
            if (x2 < x1) continue;

            map<int, int> cnt;
            for (int v : sums) cnt[v]++;

            auto eraseOne = [&](int v) -> bool {
                auto it = cnt.find(v);
                if (it == cnt.end() || it->second == 0) return false;
                if (--it->second == 0) cnt.erase(it);
                return true;
            };

            if (!eraseOne(s0)) continue;

            vector<int> X = {x1, x2};
            bool ok = true;

            while ((int)X.size() < n) {
                int mn = cnt.begin()->first;
                int y = mn - x1;
                if (y < X.back() || y < 1) { ok = false; break; }

                vector<int> pairs;
                bool possible = true;
                for (int xi : X) {
                    int v = xi + y;
                    auto it = cnt.find(v);
                    if (it == cnt.end() || it->second == 0) { possible = false; break; }
                    pairs.push_back(v);
                }
                if (!possible) { ok = false; break; }
                for (int v : pairs) eraseOne(v);
                X.push_back(y);
            }

            if (ok) { answer = X; break; }
        }

        for (int i = 0; i < (int)answer.size(); i++) {
            if (i) cout << ' ';
            cout << answer[i];
        }
        cout << '\n';
    }
    return 0;
}
