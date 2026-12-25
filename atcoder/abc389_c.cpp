#include <bits/stdc++.h>
using namespace std;

// Snake queue simulation with efficient head coordinate queries

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    // Store prefix sums of snake lengths
    vector<long long> prefix_sum;
    // Store actual lengths for pop_front
    vector<int> lengths;
    // Index of the front of the queue
    int front = 0;
    // Offset to subtract from all head coordinates
    long long offset = 0;

    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l;
            cin >> l;
            if (prefix_sum.empty()) {
                prefix_sum.push_back(0);
            } else {
                // New head coordinate = last head + last length
                prefix_sum.push_back(prefix_sum.back() + lengths.back());
            }
            lengths.push_back(l);
        } else if (type == 2) {
            // Remove front snake
            // Increase offset by its length
            offset += lengths[front];
            front++;
        } else if (type == 3) {
            int k;
            cin >> k;
            // The k-th snake from the front is at index front + k - 1
            // Its head coordinate is prefix_sum[front + k - 1] - offset
            cout << prefix_sum[front + k - 1] - offset << '\n';
        }
    }
    return 0;
}
