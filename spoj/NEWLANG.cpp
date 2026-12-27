#include <bits/stdc++.h>
using namespace std;

// Function to construct the smallest or largest N-digit number with K distinct digits
// If is_min is true, construct the smallest; else, construct the largest
string solve(int N, int K, bool is_min) {
    string res;
    set<int> used;
    for (int pos = 0; pos < N; ++pos) {
        // For first digit, can't be 0
        int d_start = (pos == 0 ? 1 : 0);
        int d_end = 9;
        vector<int> digits;
        if (is_min) {
            for (int d = d_start; d <= d_end; ++d) digits.push_back(d);
        } else {
            for (int d = d_end; d >= d_start; --d) digits.push_back(d);
        }
        bool found = false;
        for (int d : digits) {
            bool already = used.count(d);
            int new_used = used.size() + (already ? 0 : 1);
            int needed = K - new_used;
            int rem = N - 1 - pos;
            int avail = 10 - new_used;
            // needed must be >=0, <=rem, and <=avail
            if (needed >= 0 && needed <= rem && needed <= avail) {
                res += char('0' + d);
                if (!already) used.insert(d);
                found = true;
                break;
            }
        }
        // Should always find a digit (guaranteed answer exists)
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;
        string mn = solve(N, K, true);
        string mx = solve(N, K, false);
        cout << mn << ' ' << mx << '\n';
    }
    return 0;
}
