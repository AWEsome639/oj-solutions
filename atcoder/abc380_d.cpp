#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    int Q;
    cin >> Q;

    long long n = (long long)S.size();
    // After 10^100 operations, the string is effectively infinite.
    // The structure: S_0 = S, S_{i+1} = S_i + flip(S_i).
    // So S_i has length n * 2^i.
    // For a position K (1-indexed), we find the smallest i such that n * 2^i >= K.
    // Then we trace back: if K <= n * 2^{i-1}, it's in the left half (S_{i-1}),
    // otherwise it's in the right half (flip(S_{i-1})), so we flip and subtract.

    // We need to handle K up to 10^18, and n up to 2e5.
    // n * 2^i >= 10^18 => 2^i >= 10^18 / n >= 5e12 => i <= 60.
    // So we can precompute powers of 2 up to 60.

    vector<long long> pow2(61);
    pow2[0] = 1;
    for (int i = 1; i <= 60; i++) {
        pow2[i] = pow2[i-1] * 2;
    }

    // For each query, we find the answer.
    for (int q = 0; q < Q; q++) {
        long long K;
        cin >> K;

        // Find the smallest i such that n * pow2[i] >= K.
        int i = 0;
        while (n * pow2[i] < K) {
            i++;
        }

        // Now trace back from level i to level 0.
        // At level i, the string is S_i of length n * pow2[i].
        // We want the K-th character (1-indexed).
        // We'll keep track of whether we need to flip the final character.
        bool flip = false;

        while (i > 0) {
            long long half = n * pow2[i-1];
            if (K > half) {
                // It's in the right half (flip(S_{i-1})).
                // So we flip the character and subtract half.
                flip = !flip;
                K -= half;
            }
            // Now K is in the left half (S_{i-1}).
            i--;
        }

        // Now i=0, K is between 1 and n.
        char c = S[K-1];
        if (flip) {
            // Flip the case.
            if (c >= 'a' && c <= 'z') {
                c = c - 'a' + 'A';
            } else {
                c = c - 'A' + 'a';
            }
        }

        cout << c;
        if (q < Q-1) {
            cout << ' ';
        }
    }
    cout << '\n';

    return 0;
}
