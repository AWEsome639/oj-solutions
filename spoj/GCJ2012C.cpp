#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for range sum queries
struct FenwickTree {
    vector<int> bit;
    int n;

    FenwickTree(int size) : n(size), bit(size + 1, 0) {}

    void add(int idx, int delta) {
        while (idx <= n) {
            bit[idx] += delta;
            idx += idx & -idx;
        }
    }

    int sum(int idx) {
        int res = 0;
        while (idx > 0) {
            res += bit[idx];
            idx -= idx & -idx;
        }
        return res;
    }

    int rangeSum(int l, int r) {
        return sum(r) - sum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<pair<int, int>> queries(T);
    int maxB = 0;

    for (int i = 0; i < T; ++i) {
        cin >> queries[i].first >> queries[i].second;
        maxB = max(maxB, queries[i].second);
    }

    vector<int> results(T);
    vector<int> queryOrder(T);
    iota(queryOrder.begin(), queryOrder.end(), 0);

    // Sort queries by A descending
    sort(queryOrder.begin(), queryOrder.end(), [&](int i, int j) {
        return queries[i].first > queries[j].first;
    });

    FenwickTree bit(maxB);
    int n = maxB;

    for (int idx : queryOrder) {
        int A = queries[idx].first, B = queries[idx].second;

        // Process numbers >= A
        while (n >= A) {
            int num = n;
            int digits = 0, pow10 = 1;

            // Calculate number of digits and pow10
            while (pow10 <= num) {
                pow10 *= 10;
                ++digits;
            }
            pow10 /= 10;

            set<int> seenRotations;
            int rotated = num;

            // Generate all rotations
            for (int i = 0; i < digits - 1; ++i) {
                int lastDigit = rotated % 10;
                rotated = (rotated / 10) + lastDigit * pow10;

                if (rotated > num && rotated <= maxB) {
                    seenRotations.insert(rotated);
                }
            }

            // Update Fenwick Tree for unique rotations
            for (int m : seenRotations) {
                bit.add(m, 1);
            }

            --n;
        }

        // Query the Fenwick Tree for the result
        results[idx] = bit.rangeSum(A, B);
    }

    // Output results
    for (int i = 0; i < T; ++i) {
        cout << "Case #" << i + 1 << ": " << results[i] << "\n";
    }

    return 0;
}
