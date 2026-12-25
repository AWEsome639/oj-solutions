#include <bits/stdc++.h>
using namespace std;

// Function to round up x to the next multiple of 10
int round_up_10(int x) {
    return ((x + 9) / 10) * 10;
}

int main() {
    // Read the times for the five dishes
    vector<int> t(5);
    for (int i = 0; i < 5; ++i) cin >> t[i];

    int ans = INT_MAX;

    // Try all permutations of the order
    vector<int> idx = {0, 1, 2, 3, 4};
    do {
        int now = 0;
        for (int i = 0; i < 5; ++i) {
            // Order at the earliest possible time (must be multiple of 10)
            if (i > 0) now = round_up_10(now);
            now += t[idx[i]];
        }
        ans = min(ans, now);
    } while (next_permutation(idx.begin(), idx.end()));

    cout << ans << endl;
    return 0;
}
