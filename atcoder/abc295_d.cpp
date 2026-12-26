#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    long long ans = 0;
    // For each substring, check if it is happy.
    // A substring is happy iff its length is even and every digit appears an even number of times.
    // We use a bitmask of 10 bits to track parity of digit counts.
    // For each starting position l, we iterate r and maintain the parity mask.
    // If length is even and mask is 0, it's happy.
    // Since n <= 5e5, O(n^2) is too slow. We need a better approach.
    // However, note that the mask has only 2^10 = 1024 possible values.
    // For each l, we can iterate r and stop early if we exceed some bound?
    // Actually, we can use the fact that if the substring length is large, the mask must be 0.
    // But worst-case still O(n^2). We need to optimize.
    // Alternative: for each l, we only need to consider r such that the mask becomes 0 at even length.
    // We can precompute prefix masks and then for each l, we look for r where prefix_mask[r] == prefix_mask[l-1] and (r-l+1) is even.
    // But that is still O(n^2) in worst-case if we check all pairs.
    // However, note that the mask has only 1024 values. So for each l, we can store the positions where each mask occurs.
    // But we need to count pairs (l,r) with r>=l and (r-l+1) even and prefix_mask[r] == prefix_mask[l-1].
    // Let P[i] be the prefix mask up to i (0-indexed, P[0]=0, P[i] = mask of S[0..i-1]).
    // Then condition: P[r] == P[l-1] and (r - (l-1)) is even -> (r - l + 1) even -> (r - (l-1)) even.
    // So we need to count pairs (i,j) with i<j, P[i]==P[j], and (j-i) even.
    // We can do this by grouping indices by mask and parity of index.
    // For each mask value, we have two lists: indices with even index and odd index.
    // Then for each list, the number of pairs is C(k,2) where k is the size of the list.
    // But note: i and j must satisfy j-i even -> i and j have the same parity.
    // So we can count for each mask, the number of pairs of indices with the same parity.
    // However, note: i is the index in the prefix array (from 0 to n). The condition is (j-i) even -> i and j same parity.
    // So we can do:
    //   For each mask m, let even_count = number of indices i with P[i]==m and i even.
    //   let odd_count = number of indices i with P[i]==m and i odd.
    //   Then the number of pairs (i,j) with i<j and same parity is C(even_count,2) + C(odd_count,2).
    // But wait: the condition is (j-i) even -> i and j same parity. So yes.
    // However, note: the substring from l to r corresponds to i = l-1, j = r. And we require 1<=l<=r<=n -> 0<=i<j<=n.
    // So we are counting pairs (i,j) with 0<=i<j<=n, P[i]==P[j], and (j-i) even.
    // This is exactly what we need.
    // So we can compute the prefix masks and then count.
    // Let's do that.

    vector<int> P(n+1, 0);
    for (int i = 0; i < n; i++) {
        P[i+1] = P[i] ^ (1 << (S[i] - '0'));
    }

    // We'll use a map from mask to two counts: for even index and odd index.
    // But note: the index in P is from 0 to n. We care about the parity of the index.
    unordered_map<int, array<long long, 2>> cnt;
    for (int i = 0; i <= n; i++) {
        cnt[P[i]][i % 2]++;
    }

    for (auto& p : cnt) {
        long long even = p.second[0];
        long long odd = p.second[1];
        ans += even * (even - 1) / 2;
        ans += odd * (odd - 1) / 2;
    }

    cout << ans << endl;
    return 0;
}
