#include <bits/stdc++.h>
using namespace std;

// 0/1 Knapsack problem
int main() {
    int S, N;
    cin >> S >> N;
    vector<pair<int, int>> items(N);
    for (int i = 0; i < N; ++i) {
        int sz, val;
        cin >> sz >> val;
        items[i] = {sz, val};
    }
    vector<long long> dp(S + 1, 0);
    for (int i = 0; i < N; ++i) {
        int sz = items[i].first;
        int val = items[i].second;
        for (int c = S; c >= sz; --c) {
            dp[c] = max(dp[c], dp[c - sz] + val);
        }
    }
    cout << dp[S] << endl;
    return 0;
}
