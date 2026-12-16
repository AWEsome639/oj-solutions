#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int MAXN = 1605;

struct AhoCorasick {
    int go[MAXN][10];
    int fail[MAXN];
    bool bad[MAXN];
    int sz;

    void init() {
        sz = 1;
        memset(go, 0, sizeof(go));
        memset(fail, 0, sizeof(fail));
        memset(bad, 0, sizeof(bad));
    }

    void insert(const string &s) {
        int u = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            int c = s[i] - '0';
            if (go[u][c] == 0) {
                go[u][c] = sz++;
            }
            u = go[u][c];
        }
        bad[u] = true;
    }

    void build() {
        queue<int> q;
        for (int c = 0; c < 10; ++c) {
            int v = go[0][c];
            if (v != 0) {
                q.push(v);
            } else {
                go[0][c] = 0;
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            bad[u] = bad[u] || bad[fail[u]];

            for (int c = 0; c < 10; ++c) {
                int v = go[u][c];
                if (v != 0) {
                    fail[v] = go[fail[u]][c];
                    q.push(v);
                } else {
                    go[u][c] = go[fail[u]][c];
                }
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string n;
    if (!(cin >> n)) return 0;

    int m;
    cin >> m;

    AhoCorasick ac;
    ac.init();

    for (int i = 0; i < m; ++i) {
        string s;
        cin >> s;
        ac.insert(s);
    }
    ac.build();

    static int cur[2][2][MAXN];
    static int nxt[2][2][MAXN];

    memset(cur, 0, sizeof(cur));
    cur[1][0][0] = 1;

    for (int pos = 0; pos < (int)n.size(); ++pos) {
        memset(nxt, 0, sizeof(nxt));

        int nd = n[pos] - '0';

        for (int tight = 0; tight <= 1; ++tight) {
            int limit = tight ? nd : 9;

            for (int started = 0; started <= 1; ++started) {
                for (int st = 0; st < ac.sz; ++st) {
                    int val = cur[tight][started][st];
                    if (val == 0) continue;

                    for (int d = 0; d <= limit; ++d) {
                        int ntight = tight && (d == nd);

                        if (!started && d == 0) {
                            int &cell = nxt[ntight][0][0];
                            cell += val;
                            if (cell >= MOD) cell -= MOD;
                        } else {
                            int ns = ac.go[st][d];
                            if (ac.bad[ns]) continue;

                            int &cell = nxt[ntight][1][ns];
                            cell += val;
                            if (cell >= MOD) cell -= MOD;
                        }
                    }
                }
            }
        }

        memcpy(cur, nxt, sizeof(cur));
    }

    int ans = 0;
    for (int tight = 0; tight <= 1; ++tight) {
        for (int st = 0; st < ac.sz; ++st) {
            ans += cur[tight][1][st];
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
