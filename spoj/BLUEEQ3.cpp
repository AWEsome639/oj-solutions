#include <bits/stdc++.h>
using namespace std;

struct State {
    uint32_t d[21];
    uint8_t carry[22];
};

class Solver {
    int n;
    array<int, 21> a, b, c;
    int degree[21]{};
    uint32_t answer[21]{};
    int found = 0, limit = 1;

    static inline bool single(uint32_t x) { return x && !(x & (x - 1)); }

    bool propagate(State &s) {
        bool changed = true;
        while (changed) {
            changed = false;
            uint32_t fixed = 0;
            for (int i = 0; i < n; ++i) {
                if (!s.d[i]) return false;
                if (single(s.d[i])) {
                    if (fixed & s.d[i]) return false;
                    fixed |= s.d[i];
                }
            }
            for (int i = 0; i < n; ++i) {
                if (!single(s.d[i])) {
                    uint32_t nd = s.d[i] & ~fixed;
                    if (!nd) return false;
                    if (nd != s.d[i]) {
                        s.d[i] = nd;
                        changed = true;
                    }
                }
            }

            for (int p = 0; p < n; ++p) {
                const int x = a[p], y = b[p], z = c[p];
                uint32_t sx = 0, sy = 0, sz = 0;
                uint8_t sin = 0, sout = 0;
                for (int ci = 0; ci <= 1; ++ci) if (s.carry[p] & (1u << ci)) {
                    for (uint32_t mx = s.d[x]; mx; mx &= mx - 1) {
                        int vx = __builtin_ctz(mx);
                        for (uint32_t my = s.d[y]; my; my &= my - 1) {
                            int vy = __builtin_ctz(my);
                            if (x == y && vx != vy) continue;
                            int sum = vx + vy + ci;
                            int vz = sum % n;
                            int co = sum / n;
                            if (x == z && vx != vz) continue;
                            if (y == z && vy != vz) continue;
                            if (!(s.d[z] & (1u << vz))) continue;
                            if (!(s.carry[p + 1] & (1u << co))) continue;
                            sx |= 1u << vx;
                            sy |= 1u << vy;
                            sz |= 1u << vz;
                            sin |= 1u << ci;
                            sout |= 1u << co;
                        }
                    }
                }
                uint32_t nx = s.d[x] & sx, ny = s.d[y] & sy, nz = s.d[z] & sz;
                uint8_t nin = s.carry[p] & sin, nout = s.carry[p + 1] & sout;
                if (!nx || !ny || !nz || !nin || !nout) return false;
                if (nx != s.d[x]) { s.d[x] = nx; changed = true; }
                if (ny != s.d[y]) { s.d[y] = ny; changed = true; }
                if (nz != s.d[z]) { s.d[z] = nz; changed = true; }
                if (nin != s.carry[p]) { s.carry[p] = nin; changed = true; }
                if (nout != s.carry[p + 1]) { s.carry[p + 1] = nout; changed = true; }
            }
        }
        return true;
    }

    bool dfs(State s) {
        if (!propagate(s)) return false;
        int kind = -1, at = -1, best = 100, bestDegree = -1;
        for (int i = 0; i < n; ++i) {
            int cnt = __builtin_popcount(s.d[i]);
            if (cnt > 1 && (cnt < best || (cnt == best && degree[i] > bestDegree))) {
                kind = 0; at = i; best = cnt; bestDegree = degree[i];
            }
        }
        for (int i = 1; i < n; ++i) {
            int cnt = __builtin_popcount((unsigned)s.carry[i]);
            if (cnt > 1 && cnt < best) {
                kind = 1; at = i; best = cnt; bestDegree = -1;
            }
        }
        if (kind == -1) {
            if (found == 0) {
                for (int i = 0; i < n; ++i) answer[i] = s.d[i];
            }
            ++found;
            return found >= limit;
        }
        if (kind == 0) {
            uint32_t dom = s.d[at];
            for (uint32_t m = dom; m; m &= m - 1) {
                State t = s;
                t.d[at] = m & -m;
                if (dfs(t)) return true;
            }
        } else {
            for (int v = 0; v <= 1; ++v) if (s.carry[at] & (1u << v)) {
                State t = s;
                t.carry[at] = 1u << v;
                if (dfs(t)) return true;
            }
        }
        return false;
    }

public:
    int run(int base, const string &A, const string &B, const string &C, int wanted = 1) {
        n = base;
        if (n < 1 || n > 21) return 0;
        found = 0;
        limit = wanted;
        fill(degree, degree + 21, 0);
        for (int p = 0; p < n; ++p) {
            a[p] = A[n - 1 - p] - 'A';
            b[p] = B[n - 1 - p] - 'A';
            c[p] = C[n - 1 - p] - 'A';
            ++degree[a[p]]; ++degree[b[p]]; ++degree[c[p]];
        }
        State s;
        uint32_t all = n == 32 ? ~0u : ((1u << n) - 1);
        for (int i = 0; i < n; ++i) s.d[i] = all;
        for (int i = 0; i <= n; ++i) s.carry[i] = 3;
        s.carry[0] = s.carry[n] = 1;
        dfs(s);
        return found;
    }

    vector<int> result() const {
        vector<int> r(n);
        for (int i = 0; i < n; ++i) r[i] = __builtin_ctz(answer[i]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int tc = 0; tc < 10; ++tc) {
        int n;
        string A, B, C;
        if (!(cin >> n)) return 0;
        cin >> A >> B >> C;
        Solver solver;
        if (!solver.run(n, A, B, C)) return 0;
        vector<int> ans = solver.result();
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
