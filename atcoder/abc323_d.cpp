#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N;
    cin >> N;
    map<long long, long long> slime; // size -> count

    for (int i = 0; i < N; ++i) {
        long long S, C;
        cin >> S >> C;
        slime[S] += C;
    }

    // Process in increasing order of size
    for (auto it = slime.begin(); it != slime.end(); ++it) {
        long long size = it->first;
        long long cnt = it->second;
        // Number of pairs to combine
        long long pairs = cnt / 2;
        if (pairs > 0) {
            slime[size * 2] += pairs;
            it->second -= pairs * 2;
        }
        // No need to process further if only one left
    }

    // Count remaining slimes
    long long ans = 0;
    for (auto &p : slime) {
        ans += p.second;
    }
    cout << ans << '\n';
    return 0;
}
