#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long K;
    cin >> N >> K;

    // Map to store total count for each integer
    map<int, long long> cnt;

    // Read input and accumulate counts
    for (int i = 0; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        cnt[a] += b;
    }

    // Iterate in order to find the K-th smallest
    for (auto &p : cnt) {
        if (K <= p.second) {
            cout << p.first << '\n';
            return 0;
        }
        K -= p.second;
    }

    // Should not reach here
    return 0;
}
