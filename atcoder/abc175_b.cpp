#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N;
    cin >> N;
    vector<int> L(N);
    for (int i = 0; i < N; ++i) cin >> L[i];

    // Count occurrences of each length
    map<int, int> cnt;
    for (int x : L) cnt[x]++;

    // Extract unique lengths and sort
    vector<int> uniq;
    for (auto &p : cnt) uniq.push_back(p.first);
    sort(uniq.begin(), uniq.end());

    long long ans = 0;
    int M = uniq.size();

    // Enumerate all triples of different lengths
    for (int i = 0; i < M; ++i) {
        for (int j = i + 1; j < M; ++j) {
            for (int k = j + 1; k < M; ++k) {
                int a = uniq[i], b = uniq[j], c = uniq[k];
                // Check triangle inequality
                // Since a < b < c, only need to check a + b > c
                if (a + b > c) {
                    // Multiply the counts for each length
                    ans += 1LL * cnt[a] * cnt[b] * cnt[c];
                }
            }
        }
    }

    cout << ans << endl;
    return 0;
}
