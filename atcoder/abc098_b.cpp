#include <bits/stdc++.h>
using namespace std;

// Function to count number of set bits in an integer (bitmask)
int count_bits(int x) {
    int res = 0;
    while (x) {
        res += x & 1;
        x >>= 1;
    }
    return res;
}

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Precompute prefix and suffix masks
    vector<int> prefix(N + 1, 0); // prefix[i]: bitmask of S[0..i-1]
    vector<int> suffix(N + 1, 0); // suffix[i]: bitmask of S[i..N-1]

    // Build prefix masks
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] | (1 << (S[i] - 'a'));
    }
    // Build suffix masks
    for (int i = N - 1; i >= 0; --i) {
        suffix[i] = suffix[i + 1] | (1 << (S[i] - 'a'));
    }

    int ans = 0;
    // Try all cut positions (between 1 and N-1)
    for (int i = 1; i < N; ++i) {
        int common = prefix[i] & suffix[i];
        int cnt = count_bits(common);
        if (cnt > ans) ans = cnt;
    }
    cout << ans << endl;
    return 0;
}
