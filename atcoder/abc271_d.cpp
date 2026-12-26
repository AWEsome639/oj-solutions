#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, S;
    cin >> N >> S;
    vector<int> a(N), b(N);
    for (int i = 0; i < N; i++) {
        cin >> a[i] >> b[i];
    }

    // dp[i][s] = true if sum s is achievable using first i cards
    vector<vector<bool>> dp(N + 1, vector<bool>(S + 1, false));
    dp[0][0] = true;

    for (int i = 0; i < N; i++) {
        for (int s = 0; s <= S; s++) {
            if (!dp[i][s]) continue;
            if (s + a[i] <= S) dp[i + 1][s + a[i]] = true;
            if (s + b[i] <= S) dp[i + 1][s + b[i]] = true;
        }
    }

    if (!dp[N][S]) {
        cout << "No" << endl;
        return 0;
    }

    cout << "Yes" << endl;
    string ans(N, ' ');
    int cur = S;
    for (int i = N - 1; i >= 0; i--) {
        if (cur - a[i] >= 0 && dp[i][cur - a[i]]) {
            ans[i] = 'H';
            cur -= a[i];
        } else {
            ans[i] = 'T';
            cur -= b[i];
        }
    }
    cout << ans << endl;
    return 0;
}
