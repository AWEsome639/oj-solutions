#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;
    string S;
    cin >> S;

    // ac_count[i]: number of "AC" substrings in S[0..i-1]
    vector<int> ac_count(N + 1, 0);

    for (int i = 1; i < N; ++i) {
        ac_count[i + 1] = ac_count[i];
        if (S[i - 1] == 'A' && S[i] == 'C') {
            ac_count[i + 1]++;
        }
    }

    for (int q = 0; q < Q; ++q) {
        int l, r;
        cin >> l >> r;
        // l and r are 1-based, ac_count is 1-based
        // "AC" can only start at positions l to r-1
        int ans = ac_count[r] - ac_count[l];
        cout << ans << '\n';
    }

    return 0;
}
