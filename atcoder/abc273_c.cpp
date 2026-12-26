#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int &x : A) cin >> x;

    // Coordinate compression
    vector<int> vals = A;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int M = vals.size();

    // For each value, count how many distinct values are greater than it
    // Map: value -> number of distinct greater values
    unordered_map<int, int> greater_cnt;
    for (int i = 0; i < M; ++i) {
        // vals is sorted ascending
        // Number of distinct greater values = M - 1 - i
        greater_cnt[vals[i]] = M - 1 - i;
    }

    // For each K, count how many A_i have exactly K distinct greater values
    vector<int> ans(N, 0);
    for (int i = 0; i < N; ++i) {
        int k = greater_cnt[A[i]];
        if (k < N) ans[k]++;
    }

    for (int i = 0; i < N; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}
