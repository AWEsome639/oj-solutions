#include <bits/stdc++.h>
using namespace std;

// Function to check if substring S[l..r] is an 11/22 string
bool is_1122(const string& S, int l, int r) {
    int len = r - l + 1;
    if (len % 2 == 0) return false; // length must be odd
    int mid = l + len / 2;
    // Check left part: all '1'
    for (int i = l; i < mid; ++i) {
        if (S[i] != '1') return false;
    }
    // Check middle: '/'
    if (S[mid] != '/') return false;
    // Check right part: all '2'
    for (int i = mid + 1; i <= r; ++i) {
        if (S[i] != '2') return false;
    }
    return true;
}

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Precompute prefix sums of '1' and '2'
    vector<int> pre1(N + 1, 0), pre2(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        pre1[i + 1] = pre1[i] + (S[i] == '1');
        pre2[i + 1] = pre2[i] + (S[i] == '2');
    }

    int ans = 1; // At least one '/' exists, so answer is at least 1

    for (int i = 0; i < N; ++i) {
        if (S[i] != '/') continue;
        // Try to expand around i as the center
        int max_len = min(i, N - i - 1);
        int l = 0, r = max_len;
        int best = 1;
        while (l <= r) {
            int m = (l + r) / 2;
            int left = i - m;
            int right = i + m;
            int len = right - left + 1;
            // Check left part: all '1'
            int cnt1 = pre1[i] - pre1[left];
            // Check right part: all '2'
            int cnt2 = pre2[right + 1] - pre2[i + 1];
            if (cnt1 == m && cnt2 == m) {
                best = len;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        ans = max(ans, best);
    }

    cout << ans << endl;
    return 0;
}
