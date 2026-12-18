#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353LL;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> hp(n + 1);
    for (int i = 1; i <= n; ++i) cin >> hp[i];

    vector<vector<long long>> f(n + 1);
    vector<long long> alive(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        f[i].assign(hp[i] + 1, 0);
        f[i][0] = 1;
        alive[i] = 1;
    }

    vector<long long> invSmall(n + 2, 0);
    for (int i = 1; i <= n + 1; ++i) {
        invSmall[i] = mod_pow(i, MOD - 2);
    }

    int Q;
    cin >> Q;

    for (int qi = 0; qi < Q; ++qi) {
        int op;
        cin >> op;

        if (op == 0) {
            int id;
            long long u, v;
            cin >> id >> u >> v;

            long long p = (u % MOD) * mod_pow(v % MOD, MOD - 2) % MOD;
            int H = hp[id];

            vector<long long> g(H + 1, 0);
            long long np = (1 - p + MOD) % MOD;

            for (int d = 0; d < H; ++d) {
                if (f[id][d] == 0) continue;
                g[d] = (g[d] + f[id][d] * np) % MOD;
                g[d + 1] = (g[d + 1] + f[id][d] * p) % MOD;
            }
            g[H] = (g[H] + f[id][H]) % MOD;

            f[id].swap(g);

            long long s = 0;
            for (int d = 0; d < H; ++d) {
                s += f[id][d];
                if (s >= MOD) s -= MOD;
            }
            alive[id] = s;
        } else {
            int k;
            cin >> k;

            vector<int> ids(k);
            for (int j = 0; j < k; ++j) cin >> ids[j];

            vector<long long> a(k);
            for (int j = 0; j < k; ++j) a[j] = alive[ids[j]];

            vector<long long> D(k + 1, 0);
            D[0] = 1;
            int deg = 0;

            for (int j = 0; j < k; ++j) {
                long long aj = a[j];
                long long qj = (1 - aj + MOD) % MOD;
                vector<long long> nd(k + 1, 0);
                for (int s = 0; s <= deg; ++s) {
                    nd[s] = (nd[s] + D[s] * qj) % MOD;
                    nd[s + 1] = (nd[s + 1] + D[s] * aj) % MOD;
                }
                ++deg;
                D.swap(nd);
            }

            vector<long long> ans(k, 0);

            for (int j = 0; j < k; ++j) {
                long long aj = a[j];
                if (aj == 0) continue;

                long long qj = (1 - aj + MOD) % MOD;
                long long sum = 0;

                if (qj == 0) {
                    for (int s = 0; s < k; ++s) {
                        if (D[s + 1] == 0) continue;
                        sum = (sum + D[s + 1] * invSmall[s + 1]) % MOD;
                    }
                } else {
                    long long iq = mod_pow(qj, MOD - 2);
                    long long e = D[0] * iq % MOD;
                    sum = e * invSmall[1] % MOD;

                    for (int s = 1; s < k; ++s) {
                        e = (D[s] - aj * e) % MOD;
                        if (e < 0) e += MOD;
                        e = e * iq % MOD;
                        sum = (sum + e * invSmall[s + 1]) % MOD;
                    }
                }

                ans[j] = aj * sum % MOD;
            }

            for (int j = 0; j < k; ++j) {
                if (j) cout << ' ';
                cout << ans[j];
            }
            cout << '\n';
        }
    }

    for (int i = 1; i <= n; ++i) {
        long long expect = 0;
        for (int d = 0; d < hp[i]; ++d) {
            expect = (expect + f[i][d] * (hp[i] - d)) % MOD;
        }
        if (i > 1) cout << ' ';
        cout << expect;
    }
    cout << '\n';

    return 0;
}
