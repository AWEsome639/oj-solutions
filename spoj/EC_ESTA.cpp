#include <bits/stdc++.h>
using namespace std;

// This program computes running medians for each prefix of the input sequence.
// For even-sized prefixes, outputs the average as a decimal if needed.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        // max-heap for lower half
        priority_queue<int> lo;
        // min-heap for upper half
        priority_queue<int, vector<int>, greater<int>> hi;

        for (int i = 1; i <= N; ++i) {
            int x;
            cin >> x;
            // Insert into max-heap
            if (lo.empty() || x <= lo.top()) {
                lo.push(x);
            } else {
                hi.push(x);
            }

            // Balance the heaps
            if (lo.size() > hi.size() + 1) {
                hi.push(lo.top());
                lo.pop();
            } else if (hi.size() > lo.size()) {
                lo.push(hi.top());
                hi.pop();
            }

            // Output median
            if (i % 2 == 1) {
                // Odd: median is top of lo
                cout << lo.top() << '\n';
            } else {
                // Even: median is average of tops
                long long a = lo.top();
                long long b = hi.top();
                if ((a + b) % 2 == 0) {
                    cout << (a + b) / 2 << '\n';
                } else {
                    cout << (a + b) / 2 << ".5\n";
                }
            }
        }
    }
    return 0;
}
