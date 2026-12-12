#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct SAM {
    static const int MAXS = 4005;
    int ch[MAXS][26], fa[MAXS], len[MAXS];
    int cnt, lst;
    SAM() {
        memset(ch, 0, sizeof(ch));
        memset(fa, 0, sizeof(fa));
        memset(len, 0, sizeof(len));
        cnt = lst = 1;
    }
    void extend(int c) {
        int p = lst;
        int now = ++cnt;
        lst = now;
        len[now] = len[p] + 1;
        for (; p && !ch[p][c]; p = fa[p]) ch[p][c] = now;
        if (!p) { fa[now] = 1; return; }
        int x = ch[p][c];
        if (len[x] == len[p] + 1) { fa[now] = x; return; }
        int y = ++cnt;
        memcpy(ch[y], ch[x], sizeof(ch[x]));
        fa[y] = fa[x];
        len[y] = len[p] + 1;
        fa[x] = y;
        fa[now] = y;
        for (; p && ch[p][c] == x; p = fa[p]) ch[p][c] = y;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string A, B;
    cin >> A >> B;
    int n = (int)A.size(), m = (int)B.size();

    vector<array<int, 26>> nxtA(n + 1), nxtB(m + 1);
    for (int c = 0; c < 26; ++c) {
        nxtA[n][c] = n;
        nxtB[m][c] = m;
    }
    for (int i = n - 1; i >= 0; --i) {
        nxtA[i] = nxtA[i + 1];
        nxtA[i][A[i] - 'a'] = i;
    }
    for (int j = m - 1; j >= 0; --j) {
        nxtB[j] = nxtB[j + 1];
        nxtB[j][B[j] - 'a'] = j;
    }

    SAM samB;
    for (char ch : B) samB.extend(ch - 'a');

    // Q1: shortest substring of A that is not a substring of B
    int ans1 = INF;
    for (int i = 0; i < n; ++i) {
        int v = 1;
        for (int j = i; j < n; ++j) {
            int c = A[j] - 'a';
            if (!samB.ch[v][c]) {
                ans1 = min(ans1, j - i + 1);
                break;
            }
            v = samB.ch[v][c];
        }
    }

    // Q2: shortest substring of A that is not a subsequence of B
    int ans2 = INF;
    for (int i = 0; i < n; ++i) {
        int p = 0;
        for (int j = i; j < n; ++j) {
            int c = A[j] - 'a';
            p = nxtB[p][c];
            if (p == m) {
                ans2 = min(ans2, j - i + 1);
                break;
            }
            ++p;
        }
    }

    // Q3: shortest subsequence of A that is not a substring of B
    vector<int> dp(samB.cnt + 1, INF), ndp(samB.cnt + 1, INF);
    dp[1] = 0;
    int ans3 = INF;
    for (int i = 0; i < n; ++i) {
        int c = A[i] - 'a';
        ndp = dp;
        for (int v = 1; v <= samB.cnt; ++v) {
            if (dp[v] == INF) continue;
            int to = samB.ch[v][c];
            if (!to) ans3 = min(ans3, dp[v] + 1);
            else ndp[to] = min(ndp[to], dp[v] + 1);
        }
        dp.swap(ndp);
    }

    // Q4: shortest subsequence of A that is not a subsequence of B
    vector<vector<int16_t>> h(n + 1, vector<int16_t>(m + 1, (int16_t)3000));
    for (int i = n - 1; i >= 0; --i) {
        for (int j = m; j >= 0; --j) {
            int best = 3000;
            for (int c = 0; c < 26; ++c) {
                int pi = nxtA[i][c];
                if (pi == n) continue;
                int pj = nxtB[j][c];
                if (pj == m) {
                    best = 1;
                } else {
                    int val = h[pi + 1][pj + 1];
                    if (val < 3000) best = min(best, (int)val + 1);
                }
            }
            h[i][j] = (int16_t)best;
        }
    }
    int ans4 = (h[0][0] >= 3000) ? INF : h[0][0];

    cout << (ans1 >= INF ? -1 : ans1) << '\n';
    cout << (ans2 >= INF ? -1 : ans2) << '\n';
    cout << (ans3 >= INF ? -1 : ans3) << '\n';
    cout << (ans4 >= INF ? -1 : ans4) << '\n';
    return 0;
}
