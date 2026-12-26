#include <bits/stdc++.h>
using namespace std;

struct Query { int x, base, d; };

int main() {
    int n, m, q;
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    vector<unsigned long long> f0(n);
    for (int i = 0; i < n; i++) scanf("%llu", &f0[i]);
    vector<vector<int> > adj(n);
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x; --y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<Query> qs(q);
    int maxD[11] = {0};
    for (int i = 0; i < q; i++) {
        scanf("%d %d %d", &qs[i].x, &qs[i].base, &qs[i].d);
        --qs[i].x;
        if (qs[i].d > maxD[qs[i].base]) maxD[qs[i].base] = qs[i].d;
    }
    // precompute powers of adjacency matrix over each base
    vector<vector<vector<int> > > pw(11); // pw[base][k] flattened n*n
    for (int base = 2; base <= 10; base++) {
        bool used = false;
        for (int i = 0; i < q; i++) if (qs[i].base == base) { used = true; break; }
        if (!used) continue;
        int K = maxD[base] + 1;
        pw[base].resize(K);
        pw[base][0].assign(n * n, 0);
        for (int i = 0; i < n; i++)
            for (size_t j = 0; j < adj[i].size(); j++)
                pw[base][0][i * n + adj[i][j]] = 1 % base;
        for (int k = 1; k < K; k++) {
            const vector<int>& A = pw[base][k - 1];
            vector<int> C(n * n, 0);
            for (int i = 0; i < n; i++) {
                for (int t = 0; t < n; t++) {
                    int av = A[i * n + t];
                    if (!av) continue;
                    const int* brow = &A[t * n];
                    int* crow = &C[i * n];
                    for (int j = 0; j < n; j++) crow[j] += av * brow[j];
                }
            }
            for (int i = 0; i < n * n; i++) C[i] %= base;
            pw[base][k] = move(C);
        }
    }
    unsigned long long lastDay[11] = {0};
    string out;
    char buf[32];
    for (int qi = 0; qi < q; qi++) {
        int x = qs[qi].x, base = qs[qi].base, d = qs[qi].d;
        unsigned long long day = lastDay[base] + (1ULL << d);
        lastDay[base] = day;
        vector<int> v(n, 0), nv(n, 0);
        v[x] = 1 % base;
        for (int k = 0; day >> k; k++) {
            if (!((day >> k) & 1ULL)) continue;
            const vector<int>& M = pw[base][k];
            fill(nv.begin(), nv.end(), 0);
            for (int i = 0; i < n; i++) {
                int vi = v[i];
                if (!vi) continue;
                const int* row = &M[i * n];
                for (int j = 0; j < n; j++) nv[j] += vi * row[j];
            }
            for (int j = 0; j < n; j++) v[j] = nv[j] % base;
        }
        // digits count
        unsigned long long mx = 0;
        for (int i = 0; i < n; i++) if (f0[i] > mx) mx = f0[i];
        int L = 0;
        unsigned long long tmp = mx;
        do { L++; tmp /= base; } while (tmp);
        unsigned long long ans = 0, pwBase = 1;
        for (int p = 0; p < L; p++) {
            int dig = 0;
            for (int i = 0; i < n; i++) {
                unsigned long long val = f0[i];
                for (int t = 0; t < p; t++) val /= base;
                int di = (int)(val % base);
                dig += v[i] * di;
            }
            dig %= base;
            ans += (unsigned long long)dig * pwBase;
            pwBase *= base;
        }
        int len = snprintf(buf, sizeof(buf), "%llu\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
