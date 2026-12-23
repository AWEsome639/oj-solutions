#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        // Map to store prefix sums and their frequencies
        unordered_map<long long, int> prefix_count;
        prefix_count[0] = 1; // To handle cases where prefix sum itself is zero

        long long prefix_sum = 0;
        long long zero_sum_count = 0;

        for (int i = 0; i < n; ++i) {
            prefix_sum += a[i];

            // If prefix_sum has been seen before, it means there are sequences
            // ending at the current index with sum zero
            if (prefix_count.find(prefix_sum) != prefix_count.end()) {
                zero_sum_count += prefix_count[prefix_sum];
            }

            // Increment the count of the current prefix_sum
            ++prefix_count[prefix_sum];
        }

        cout << zero_sum_count << '\n';
    }

    return 0;
}
