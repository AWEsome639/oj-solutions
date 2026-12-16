#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
const int MAXN = 6005;

int nxt[MAXN][26];
int failArr[MAXN];
bool badNode[MAXN];
int nodeCount = 0;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        int p = 0;
        for (char c : s) {
            int k = c - 'A';
            if (nxt[p][k] == 0) {
                nxt[p][k] = ++nodeCount;
            }
            p = nxt[p][k];
        }
        badNode[p] = true;
    }

    queue<int> q;
    for (int c = 0; c < 26; ++c) {
        if (nxt[0][c] != 0) {
            failArr[nxt[0][c]] = 0;
            q.push(nxt[0][c]);
        }
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        if (badNode[failArr[v]]) {
            badNode[v] = true;
        }

        for (int c = 0; c < 26; ++c) {
            int u = nxt[v][c];
            if (u != 0) {
                failArr[u] = nxt[failArr[v]][c];
                q.push(u);
            } else {
                nxt[v][c] = nxt[failArr[v]][c];
            }
        }
    }

    vector<vector<int>> dp(m + 1, vector<int>(nodeCount + 1, 0));
    dp[0][0] = 1;

    for (int len = 0; len < m; ++len) {
        for (int v = 0; v <= nodeCount; ++v) {
            if (dp[len][v] == 0) continue;
            for (int c = 0; c < 26; ++c) {
                int u = nxt[v][c];
                if (!badNode[u]) {
                    dp[len + 1][u] += dp[len][v];
                    if (dp[len + 1][u] >= MOD) {
                        dp[len + 1][u] -= MOD;
                    }
                }
            }
        }
    }

    long long total = 1;
    for (int i = 0; i < m; ++i) {
        total = total * 26 % MOD;
    }

    long long safe = 0;
    for (int v = 0; v <= nodeCount; ++v) {
        safe += dp[m][v];
        if (safe >= MOD) {
            safe -= MOD;
        }
    }

    long long answer = (total - safe) % MOD;
    if (answer < 0) {
        answer += MOD;
    }
    cout << answer << '\n';
    return 0;
}
