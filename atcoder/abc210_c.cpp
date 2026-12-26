#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N, K;
    cin >> N >> K;
    vector<int> c(N);
    for (int i = 0; i < N; ++i) {
        cin >> c[i];
    }

    // Map to count occurrences of each color in the current window
    unordered_map<int, int> color_count;
    int distinct = 0;
    int ans = 0;

    // Initialize the first window
    for (int i = 0; i < K; ++i) {
        if (color_count[c[i]] == 0) {
            ++distinct;
        }
        ++color_count[c[i]];
    }
    ans = distinct;

    // Slide the window
    for (int i = K; i < N; ++i) {
        // Remove the leftmost candy
        int left_color = c[i - K];
        --color_count[left_color];
        if (color_count[left_color] == 0) {
            --distinct;
        }
        // Add the new rightmost candy
        int right_color = c[i];
        if (color_count[right_color] == 0) {
            ++distinct;
        }
        ++color_count[right_color];
        // Update answer
        if (distinct > ans) ans = distinct;
    }

    // Output the answer
    cout << ans << '\n';
    return 0;
}
