#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, p;
    cin >> n >> p;
    vector<array<int, 12>> opt(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < 12; ++j) cin >> opt[i][j];
    int TL, TG;
    cin >> TL >> TG;
    vector<char> dp(p * p, 0), ndp(p * p, 0);
    dp[0] = 1;
    for (int i = 0; i < n; ++i) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int l = 0; l < p; ++l) {
            for (int g = 0; g < p; ++g) {
                if (!dp[l * p + g]) continue;
                for (int c = 0; c < 6; ++c) {
                    int nl = (l + opt[i][2 * c]) % p;
                    int ng = (g + opt[i][2 * c + 1]) % p;
                    ndp[nl * p + ng] = 1;
                }
            }
        }
        dp.swap(ndp);
    }
    if (dp[TL * p + TG]) cout << "Chaotic Evil\n";
    else cout << "Not a true problem setter\n";
    return 0;
}
// Time: O(n p^2 * 6), Memory: O(p^2)
