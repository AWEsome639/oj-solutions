#include <bits/stdc++.h>
using namespace std;

const int MOD = 100000;

int pairWays(char a, char b) {
    if (a == '?' && b == '?') return 3;
    if (a == '?') {
        if (b == ')' || b == ']' || b == '}') return 1;
        return 0;
    }
    if (b == '?') {
        if (a == '(' || a == '[' || a == '{') return 1;
        return 0;
    }
    if ((a == '(' && b == ')') || (a == '[' && b == ']') || (a == '{' && b == '}')) return 1;
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;
    cin >> N >> s;

    vector<vector<int>> dp(N, vector<int>(N, 0));
    vector<vector<int>> cap(N, vector<int>(N, 0));

    auto getMod = [&](int l, int r) -> int { return l > r ? 1 : dp[l][r]; };
    auto getCap = [&](int l, int r) -> int { return l > r ? 1 : cap[l][r]; };

    for (int len = 2; len <= N; len += 2) {
        for (int l = 0; l + len - 1 < N; ++l) {
            int r = l + len - 1;
            long long total = 0;
            int totalCap = 0;
            for (int k = l + 1; k <= r; k += 2) {
                int pw = pairWays(s[l], s[k]);
                if (pw == 0) continue;
                long long left = getMod(l + 1, k - 1);
                long long right = getMod(k + 1, r);
                total = (total + (long long)pw * left % MOD * right) % MOD;
                long long tcap = (long long)pw * getCap(l + 1, k - 1) * getCap(k + 1, r);
                if (tcap > MOD) tcap = MOD;
                totalCap += (int)tcap;
                if (totalCap > MOD) totalCap = MOD;
            }
            dp[l][r] = (int)(total % MOD);
            cap[l][r] = totalCap;
        }
    }

    if (cap[0][N - 1] < MOD) {
        printf("%d\n", dp[0][N - 1]);
    } else {
        printf("%05d\n", dp[0][N - 1]);
    }
    return 0;
}
