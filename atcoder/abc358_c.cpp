#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<int> stand(N); // Each stand's flavors as bitmask

    // Read input and convert to bitmask
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        int mask = 0;
        for (int j = 0; j < M; ++j) {
            if (s[j] == 'o') {
                mask |= (1 << j);
            }
        }
        stand[i] = mask;
    }

    int all_flavors = (1 << M) - 1;
    int ans = N + 1; // Initialize with impossible large value

    // Try all subsets of stands
    for (int mask = 1; mask < (1 << N); ++mask) {
        int flavors = 0;
        int cnt = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                flavors |= stand[i];
                ++cnt;
            }
        }
        if (flavors == all_flavors) {
            ans = min(ans, cnt);
        }
    }

    cout << ans << endl;
    return 0;
}
