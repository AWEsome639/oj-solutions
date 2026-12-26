#include <bits/stdc++.h>
using namespace std;

// Testimony: (person, is_honest)
typedef pair<int, int> Testimony;

int main() {
    int N;
    cin >> N;
    vector<vector<Testimony>> testimonies(N);
    for (int i = 0; i < N; ++i) {
        int A;
        cin >> A;
        for (int j = 0; j < A; ++j) {
            int x, y;
            cin >> x >> y;
            --x; // 0-based index
            testimonies[i].emplace_back(x, y);
        }
    }

    int ans = 0;
    // Try all subsets of people (bitmask: 1=honest, 0=unkind)
    for (int mask = 0; mask < (1 << N); ++mask) {
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            if ((mask >> i) & 1) { // i is honest
                for (auto &t : testimonies[i]) {
                    int x = t.first;
                    int y = t.second;
                    // If testimony contradicts the current mask, not valid
                    if (((mask >> x) & 1) != y) {
                        ok = false;
                        break;
                    }
                }
            }
            if (!ok) break;
        }
        if (ok) {
            int cnt = __builtin_popcount(mask);
            ans = max(ans, cnt);
        }
    }
    cout << ans << endl;
    return 0;
}
