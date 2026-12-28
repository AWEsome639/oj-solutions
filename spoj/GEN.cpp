#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
const int ALPHA = 26;

struct Matrix {
    int n;
    vector<vector<int>> a;
    Matrix(int n = 0) : n(n), a(n, vector<int>(n, 0)) {}
    Matrix operator*(const Matrix& other) const {
        Matrix res(n);
        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < n; ++k) if (a[i][k]) {
                int aik = a[i][k];
                for (int j = 0; j < n; ++j) if (other.a[k][j]) {
                    res.a[i][j] = (res.a[i][j] + aik * other.a[k][j]) % MOD;
                }
            }
        }
        return res;
    }
};

Matrix mat_pow(Matrix base, int exp) {
    int n = base.n;
    Matrix res(n);
    for (int i = 0; i < n; ++i) res.a[i][i] = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base;
        base = base * base;
        exp >>= 1;
    }
    return res;
}

int mod_pow(int a, int b) {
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

    int N, L;
    while (cin >> N >> L) {
        vector<string> words(N);
        for (int i = 0; i < N; ++i) cin >> words[i];

        // Build Aho-Corasick
        vector<array<int, ALPHA>> nxt(1);
        nxt[0].fill(0);
        vector<int> fail(1, 0);
        vector<bool> bad(1, false);

        for (const string& w : words) {
            int cur = 0;
            for (char ch : w) {
                int c = ch - 'A';
                if (nxt[cur][c] == 0) {
                    nxt[cur][c] = (int)nxt.size();
                    nxt.push_back({});
                    nxt.back().fill(0);
                    fail.push_back(0);
                    bad.push_back(false);
                }
                cur = nxt[cur][c];
            }
            bad[cur] = true;
        }

        // BFS to build fail links and propagate bad
        queue<int> q;
        for (int c = 0; c < ALPHA; ++c) {
            if (nxt[0][c] != 0) {
                int v = nxt[0][c];
                fail[v] = 0;
                q.push(v);
            }
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (bad[fail[u]]) bad[u] = true;
            for (int c = 0; c < ALPHA; ++c) {
                int v = nxt[u][c];
                if (v != 0) {
                    fail[v] = nxt[fail[u]][c];
                    q.push(v);
                } else {
                    nxt[u][c] = nxt[fail[u]][c];
                }
            }
        }

        // Collect non-bad states
        int S = (int)nxt.size();
        vector<int> state_id(S, -1);
        int cnt = 0;
        for (int i = 0; i < S; ++i) {
            if (!bad[i]) state_id[i] = cnt++;
        }

        // Build transition matrix for avoiding states
        Matrix T(cnt);
        for (int i = 0; i < S; ++i) {
            if (bad[i]) continue;
            int id = state_id[i];
            for (int c = 0; c < ALPHA; ++c) {
                int v = nxt[i][c];
                if (!bad[v]) {
                    T.a[id][state_id[v]] = (T.a[id][state_id[v]] + 1) % MOD;
                }
            }
        }

        // Compute avoiding count = sum over states of (e_start * T^L)
        Matrix P = mat_pow(T, L);
        int avoiding = 0;
        int start_id = state_id[0];
        for (int j = 0; j < cnt; ++j) {
            avoiding = (avoiding + P.a[start_id][j]) % MOD;
        }

        int total = mod_pow(26, L);
        int ans = (total - avoiding) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << "\n";
    }

    return 0;
}
