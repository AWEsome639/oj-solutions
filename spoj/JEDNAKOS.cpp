#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    string line;
    while (getline(cin, line)) {
        size_t pos = line.find('=');
        if (pos == string::npos) continue;
        string A = line.substr(0, pos);
        int S = stoi(line.substr(pos + 1));
        while (!A.empty() && (A.back() == '\r' || A.back() == ' ' || A.back() == '\t')) A.pop_back();
        while (!A.empty() && (A.front() == ' ' || A.front() == '\t')) A.erase(A.begin());
        int n = (int)A.size();
        vector<int> nextNZ(n + 1, n);
        for (int i = n - 1; i >= 0; i--) {
            nextNZ[i] = (A[i] != '0') ? i : nextNZ[i + 1];
        }
        vector<vector<pair<int,int>>> trans(n);
        for (int i = 0; i < n; i++) {
            int z = nextNZ[i];
            if (z == n) {
                trans[i].push_back({n, 0});
            } else {
                int val = 0;
                for (int j = z; j < n && j < z + 5; j++) {
                    val = val * 10 + (A[j] - '0');
                    if (val > S) break;
                    trans[i].push_back({j + 1, val});
                }
            }
        }
        const int INF = 1e9;
        vector<vector<int>> dp(n + 1, vector<int>(S + 1, INF));
        dp[0][0] = 0;
        for (int i = 0; i < n; i++) {
            for (int sum = 0; sum <= S; sum++) {
                int cur = dp[i][sum];
                if (cur >= INF) continue;
                for (auto [j, val] : trans[i]) {
                    if (sum + val <= S && cur + 1 < dp[j][sum + val])
                        dp[j][sum + val] = cur + 1;
                }
            }
        }
        cout << dp[n][S] - 1 << '\n';
    }
    return 0;
}
