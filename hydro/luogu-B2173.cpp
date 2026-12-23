#include <bits/stdc++.h>
using namespace std;

// Function to solve the bounded knapsack problem
int main() {
    // Input reading
    int n, V;
    cin >> n >> V;

    // DP array to store the maximum value for each capacity
    vector<int> dp(V + 1, 0);

    for (int i = 0; i < n; ++i) {
        int wi, vali, ci;
        cin >> wi >> vali >> ci;

        // Perform multiple knapsack optimization using binary splitting
        for (int k = 1; ci > 0; k <<= 1) {
            int count = min(k, ci);
            int weight = count * wi;
            int value = count * vali;
            ci -= count;

            // Update the DP array for this group of items
            for (int j = V; j >= weight; --j) {
                dp[j] = max(dp[j], dp[j - weight] + value);
            }
        }
    }

    // Output the maximum value that can be achieved
    cout << dp[V] << endl;

    return 0;
}
