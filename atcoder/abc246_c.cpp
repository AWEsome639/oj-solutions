#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Input
    int N;
    long long K, X;
    cin >> N >> K >> X;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    // First, for each item, use as many coupons as possible to reduce its price to below X
    // For each item, use min(A_i / X, K) coupons
    vector<long long> remain(N);
    long long coupons_used = 0;
    for (int i = 0; i < N; ++i) {
        long long use = min(A[i] / X, K - coupons_used);
        A[i] -= use * X;
        coupons_used += use;
        // If coupons_used reaches K, break
        if (coupons_used == K) {
            // No more coupons left
            for (int j = i + 1; j < N; ++j) remain[j] = A[j];
            break;
        }
    }

    // Now, if there are coupons left, use them to reduce the largest remaining prices to 0
    // Sort the remaining prices in descending order
    vector<long long> rest;
    for (int i = 0; i < N; ++i) rest.push_back(A[i]);
    sort(rest.rbegin(), rest.rend());

    long long ans = 0;
    long long coupons_left = K - coupons_used;
    for (int i = 0; i < N; ++i) {
        if (coupons_left > 0 && rest[i] > 0) {
            // Use one coupon to reduce this price to 0
            rest[i] = 0;
            --coupons_left;
        }
        ans += rest[i];
    }

    cout << ans << '\n';
    return 0;
}
