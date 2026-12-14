#include <bits/stdc++.h>
using namespace std;

static inline bool horiz(char c) { return c == 'L' || c == 'R'; }

void applyOp(vector<vector<int>>& a, char c) {
    int R = (int)a.size(), C = (int)a[0].size();
    if (c == 'L') {
        for (int i = 0; i < R; ++i) {
            vector<int> col;
            for (int j = 0; j < C; ++j) if (a[i][j] != -1) col.push_back(a[i][j]);
            for (int j = 0; j < C; ++j) a[i][j] = -1;
            for (int k = 0; k < (int)col.size(); ++k) a[i][k] = col[k];
        }
    } else if (c == 'R') {
        for (int i = 0; i < R; ++i) {
            vector<int> col;
            for (int j = 0; j < C; ++j) if (a[i][j] != -1) col.push_back(a[i][j]);
            for (int j = 0; j < C; ++j) a[i][j] = -1;
            for (int k = 0; k < (int)col.size(); ++k)
                a[i][C - (int)col.size() + k] = col[k];
        }
    } else if (c == 'U') {
        for (int j = 0; j < C; ++j) {
            vector<int> col;
            for (int i = 0; i < R; ++i) if (a[i][j] != -1) col.push_back(a[i][j]);
            for (int i = 0; i < R; ++i) a[i][j] = -1;
            for (int k = 0; k < (int)col.size(); ++k) a[k][j] = col[k];
        }
    } else {
        for (int j = 0; j < C; ++j) {
            vector<int> col;
            for (int i = 0; i < R; ++i) if (a[i][j] != -1) col.push_back(a[i][j]);
            for (int i = 0; i < R; ++i) a[i][j] = -1;
            for (int k = 0; k < (int)col.size(); ++k)
                a[R - (int)col.size() + k][j] = col[k];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int R, C;
        cin >> R >> C;
        vector<vector<int>> a(R, vector<int>(C, -1));
        for (int i = 0; i < R; ++i) {
            string row;
            cin >> row;
            for (int j = 0; j < C; ++j)
                if (row[j] != '.') a[i][j] = row[j] - 'a';
        }
        string s;
        cin >> s;

        vector<char> st;
        for (char c : s) {
            while (!st.empty() && horiz(st.back()) == horiz(c)) st.pop_back();
            if (st.size() < 2 || st[st.size() - 2] != c) st.push_back(c);
        }
        int Q = (int)st.size();

        if (Q <= 8) {
            for (char c : st) applyOp(a, c);
        } else {
            int tmp = 4 + Q % 4;
            for (int i = 0; i < tmp; ++i) applyOp(a, st[i]);
            int rem = Q - tmp;
            vector<vector<int>> idx(R, vector<int>(C, -1));
            for (int i = 0; i < R; ++i)
                for (int j = 0; j < C; ++j)
                    if (a[i][j] != -1) idx[i][j] = i * C + j;
            for (int i = 0; i < 4; ++i) applyOp(idx, st[tmp + i]);
            int total = R * C;
            vector<int> fa(total, -1);
            for (int i = 0; i < R; ++i)
                for (int j = 0; j < C; ++j)
                    if (idx[i][j] != -1) fa[idx[i][j]] = i * C + j;
            int cycles = rem / 4;
            vector<int> vis(total, 0);
            vector<vector<int>> b(R, vector<int>(C, -1));
            for (int i = 0; i < R; ++i) {
                for (int j = 0; j < C; ++j) {
                    int u = i * C + j;
                    if (a[i][j] == -1 || vis[u]) continue;
                    vector<int> cyc;
                    int v = u;
                    while (v != -1 && !vis[v]) {
                        vis[v] = 1;
                        cyc.push_back(v);
                        v = fa[v];
                    }
                    int len = (int)cyc.size();
                    int off = cycles % len;
                    for (int k = 0; k < len; ++k) {
                        int src = cyc[k];
                        int dst = cyc[(k + off) % len];
                        int si = src / C, sj = src % C;
                        int di = dst / C, dj = dst % C;
                        b[di][dj] = a[si][sj];
                    }
                }
            }
            a.swap(b);
        }

        for (int i = 0; i < R; ++i) {
            string row(C, '.');
            for (int j = 0; j < C; ++j)
                if (a[i][j] != -1) row[j] = (char)('a' + a[i][j]);
            cout << row << '\n';
        }
    }
    return 0;
}
// Time: O(sum mn), Memory: O(mn)
