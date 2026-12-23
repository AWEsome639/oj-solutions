#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long C[65][65] = {};
    for (int i = 0; i <= 64; ++i) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
    }

    int T;
    cin >> T;
    while (T--) {
        unsigned long long N;
        cin >> N;

        int p = 0;
        unsigned long long cur = 1;
        while (cur < N) {
            cur <<= 1;
            ++p;
        }

        long long ans = 0;
        for (int k = 1; 2 * k <= p; ++k) {
            ans += C[2 * k - 1][k - 1];
        }

        if (p == 1) {
            ++ans;
        }

        cout << ans << '\n';
    }

    return 0;
}
