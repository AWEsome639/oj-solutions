#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

struct Node {
    int ch[10];
    int fail;
    bool bad;
    Node() { fill(ch, ch + 10, 0); fail = 0; bad = false; }
};

vector<Node> ac;

void insert(const string &s) {
    int u = 0;
    for (char c : s) {
        int d = c - '0';
        if (!ac[u].ch[d]) {
            ac.push_back(Node());
            ac[u].ch[d] = (int)ac.size() - 1;
        }
        u = ac[u].ch[d];
    }
    ac[u].bad = true;
}

void build() {
    queue<int> q;
    for (int d = 0; d < 10; d++) {
        int v = ac[0].ch[d];
        if (v) { ac[v].fail = 0; q.push(v); }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int d = 0; d < 10; d++) {
            int v = ac[u].ch[d];
            if (v) {
                ac[v].fail = ac[ac[u].fail].ch[d];
                ac[v].bad = ac[v].bad || ac[ac[v].fail].bad;
                q.push(v);
            } else {
                ac[u].ch[d] = ac[ac[u].fail].ch[d];
            }
        }
    }
}

int main() {
    string N;
    cin >> N;
    int M; cin >> M;
    ac.push_back(Node());
    for (int i = 0; i < M; i++) {
        string s; cin >> s;
        insert(s);
    }
    build();
    int S = (int)ac.size();

    // dp[tight][started][state]
    static int dp[2][2][1505];
    static int ndp[2][2][1505];
    dp[1][0][0] = 1;
    int len = (int)N.size();
    for (int pos = 0; pos < len; pos++) {
        memset(ndp, 0, sizeof(ndp));
        int lim = N[pos] - '0';
        for (int tight = 0; tight < 2; tight++) {
            for (int started = 0; started < 2; started++) {
                for (int u = 0; u < S; u++) {
                    int val = dp[tight][started][u];
                    if (!val) continue;
                    int upper = tight ? lim : 9;
                    for (int d = 0; d <= upper; d++) {
                        int nt = (tight && d == lim) ? 1 : 0;
                        int ns = started || d != 0;
                        int nu;
                        if (!ns) nu = 0;
                        else {
                            nu = ac[u].ch[d];
                            if (ac[nu].bad) continue;
                        }
                        ndp[nt][ns][nu] = (ndp[nt][ns][nu] + val) % MOD;
                    }
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }
    long long ans = 0;
    for (int tight = 0; tight < 2; tight++)
        for (int u = 0; u < S; u++)
            ans = (ans + dp[tight][1][u]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
// Time: O(len * S * 10), Memory: O(S)
