#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];

    vector<char> dp(X + 1, false);
    dp[0] = true;
    for (int i = 0; i < N; i++) {
        vector<int> rem(X + 1, -1);
        for (int s = 0; s <= X; s++) {
            if (dp[s]) {
                rem[s] = B[i];
            } else if (s >= A[i] && rem[s - A[i]] > 0) {
                rem[s] = rem[s - A[i]] - 1;
                dp[s] = true;
            }
        }
    }

    cout << (dp[X] ? "Yes\n" : "No\n");
    return 0;
}
