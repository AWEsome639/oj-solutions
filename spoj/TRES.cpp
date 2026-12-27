#include <bits/stdc++.h>
using namespace std;

struct State {
    long long cnt;
    long long sum;
};

long long memoCnt[20][2][10][20];
long long memoSum[20][2][10][20];
bool vis[20][2][10][20];

State dfs(int pos, bool tight, bool started, int prev, int run, const string &s) {
    if (pos == (int)s.size()) {
        if (!started) return {1, 0};
        return {1, (long long)prev * run * run};
    }
    if (!tight && started && vis[pos][1][prev][run]) {
        return {memoCnt[pos][1][prev][run], memoSum[pos][1][prev][run]};
    }
    if (!tight && !started && vis[pos][0][0][0]) {
        return {memoCnt[pos][0][0][0], memoSum[pos][0][0][0]};
    }
    int lim = tight ? s[pos] - '0' : 9;
    State res = {0, 0};
    for (int d = 0; d <= lim; ++d) {
        bool ntight = tight && (d == lim);
        if (!started && d == 0) {
            State child = dfs(pos + 1, ntight, false, 0, 0, s);
            res.cnt += child.cnt;
            res.sum += child.sum;
        } else if (!started) {
            State child = dfs(pos + 1, ntight, true, d, 1, s);
            res.cnt += child.cnt;
            res.sum += child.sum;
        } else {
            if (d == prev) {
                State child = dfs(pos + 1, ntight, true, d, run + 1, s);
                res.cnt += child.cnt;
                res.sum += child.sum;
            } else {
                State child = dfs(pos + 1, ntight, true, d, 1, s);
                long long add = (long long)prev * run * run * child.cnt + child.sum;
                res.cnt += child.cnt;
                res.sum += add;
            }
        }
    }
    if (!tight) {
        if (started) {
            vis[pos][1][prev][run] = true;
            memoCnt[pos][1][prev][run] = res.cnt;
            memoSum[pos][1][prev][run] = res.sum;
        } else {
            vis[pos][0][0][0] = true;
            memoCnt[pos][0][0][0] = res.cnt;
            memoSum[pos][0][0][0] = res.sum;
        }
    }
    return res;
}

long long solve(long long n) {
    if (n <= 0) return 0;
    string s = to_string(n);
    memset(vis, 0, sizeof(vis));
    State res = dfs(0, true, false, 0, 0, s);
    return res.sum;
}

int main() {
    long long A, B;
    cin >> A >> B;
    cout << solve(B) - solve(A - 1) << "\n";
    return 0;
}
