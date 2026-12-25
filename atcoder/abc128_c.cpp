#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> bulbs(M); // bulbs[i]: list of switches connected to bulb i
    for (int i = 0; i < M; ++i) {
        int k;
        cin >> k;
        bulbs[i].resize(k);
        for (int j = 0; j < k; ++j) {
            int s;
            cin >> s;
            bulbs[i][j] = s - 1; // 0-based index
        }
    }
    vector<int> p(M);
    for (int i = 0; i < M; ++i) {
        cin >> p[i];
    }

    int ans = 0;
    // Iterate all possible switch states (bitmask)
    for (int mask = 0; mask < (1 << N); ++mask) {
        bool ok = true;
        for (int i = 0; i < M; ++i) {
            int cnt = 0;
            for (int sw : bulbs[i]) {
                if (mask & (1 << sw)) ++cnt;
            }
            if (cnt % 2 != p[i]) {
                ok = false;
                break;
            }
        }
        if (ok) ++ans;
    }
    cout << ans << endl;
    return 0;
}
