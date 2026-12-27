#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
const int MAXN = 6005;
const int ALPHA = 26;

int trie[MAXN][ALPHA];
int fail[MAXN];
bool bad[MAXN];
int nodeCnt = 0;

void insertWord(const string &s) {
    int cur = 0;
    for (char c : s) {
        int idx = c - 'A';
        if (trie[cur][idx] == 0) {
            trie[cur][idx] = ++nodeCnt;
        }
        cur = trie[cur][idx];
    }
    bad[cur] = true;
}

void buildAC() {
    queue<int> q;
    for (int i = 0; i < ALPHA; ++i) {
        if (trie[0][i] != 0) {
            fail[trie[0][i]] = 0;
            q.push(trie[0][i]);
        } else {
            trie[0][i] = 0;
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (bad[fail[u]]) bad[u] = true;
        for (int i = 0; i < ALPHA; ++i) {
            int v = trie[u][i];
            if (v != 0) {
                fail[v] = trie[fail[u]][i];
                q.push(v);
            } else {
                trie[u][i] = trie[fail[u]][i];
            }
        }
    }
}

int modPow(int a, int b) {
    int res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        insertWord(s);
    }

    buildAC();

    vector<vector<int>> dp(m + 1, vector<int>(nodeCnt + 1, 0));
    dp[0][0] = 1;

    for (int len = 0; len < m; ++len) {
        for (int state = 0; state <= nodeCnt; ++state) {
            if (dp[len][state] == 0) continue;
            if (bad[state]) continue;
            for (int c = 0; c < ALPHA; ++c) {
                int nxt = trie[state][c];
                if (bad[nxt]) continue;
                dp[len + 1][nxt] = (dp[len + 1][nxt] + dp[len][state]) % MOD;
            }
        }
    }

    int total = modPow(26, m);
    int avoid = 0;
    for (int state = 0; state <= nodeCnt; ++state) {
        avoid = (avoid + dp[m][state]) % MOD;
    }

    int ans = (total - avoid + MOD) % MOD;
    cout << ans << '\n';

    return 0;
}
