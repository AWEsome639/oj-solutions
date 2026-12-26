#include <bits/stdc++.h>
using namespace std;

string A, B;
int dp[82][82];
string cur;
vector<string> res;

void dfs(int i, int j) {
    int L = dp[i][j];
    if (L == 0) {
        res.push_back(cur);
        return;
    }
    for (int c = 0; c < 26; c++) {
        char ch = char('a' + c);
        int pi = -1, pj = -1;
        for (int x = i; x < (int)A.size(); x++) if (A[x] == ch) { pi = x; break; }
        if (pi < 0) continue;
        for (int x = j; x < (int)B.size(); x++) if (B[x] == ch) { pj = x; break; }
        if (pj < 0) continue;
        if (dp[pi][pj] == L) {
            cur.push_back(ch);
            dfs(pi + 1, pj + 1);
            cur.pop_back();
        }
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char a[100], b[100];
    for (int tc = 0; tc < T; tc++) {
        scanf("%s %s", a, b);
        A = a; B = b;
        int n = (int)A.size(), m = (int)B.size();
        for (int i = 0; i <= n; i++) dp[i][m] = 0;
        for (int j = 0; j <= m; j++) dp[n][j] = 0;
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                if (A[i] == B[j]) dp[i][j] = dp[i + 1][j + 1] + 1;
                else dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
            }
        }
        res.clear();
        cur.clear();
        dfs(0, 0);
        if (tc > 0) printf("\n");
        for (size_t k = 0; k < res.size(); k++) printf("%s\n", res[k].c_str());
    }
    return 0;
}
