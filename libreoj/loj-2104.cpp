#include <bits/stdc++.h>
// 2104: place non-attacking pieces on n x m board, m <= 6, mod 2^32
using namespace std;

typedef unsigned int u32;

int n, m, p, k;
int templ[3][10];

int main() {
    scanf("%d %d", &n, &m);
    scanf("%d %d", &p, &k);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < p; c++)
            scanf("%d", &templ[r][c]);

    vector<int> off[3];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < p; c++)
            if (templ[r][c]) off[r].push_back(c - k);

    int S = 1 << m;
    vector<bool> valid(S, false);
    for (int mask = 0; mask < S; mask++) {
        bool ok = true;
        for (int j = 0; j < m && ok; j++) {
            if (!(mask >> j & 1)) continue;
            for (int dc : off[1]) {
                if (dc == 0) continue;
                int q = j + dc;
                if (q >= 0 && q < m && (mask >> q & 1)) { ok = false; break; }
            }
        }
        valid[mask] = ok;
    }

    auto attackMask = [&](int mask, const vector<int>& offs) {
        int res = 0;
        for (int j = 0; j < m; j++)
            if (mask >> j & 1)
                for (int dc : offs) {
                    int q = j + dc;
                    if (q >= 0 && q < m) res |= 1 << q;
                }
        return res;
    };

    // transition matrix T[a][b]: row a above row b
    vector<vector<u32>> T(S, vector<u32>(S, 0));
    for (int a = 0; a < S; a++) {
        if (!valid[a]) continue;
        int atk2 = attackMask(a, off[2]); // lower attacked by upper
        for (int b = 0; b < S; b++) {
            if (!valid[b]) continue;
            if (b & atk2) continue;
            int atk0 = attackMask(b, off[0]); // upper attacked by lower
            if (a & atk0) continue;
            T[a][b] = 1;
        }
    }

    // matrix multiply mod 2^32 (natural u32 overflow)
    auto mul = [&](const vector<vector<u32>>& A, const vector<vector<u32>>& B) {
        vector<vector<u32>> C(S, vector<u32>(S, 0));
        for (int i = 0; i < S; i++)
            for (int t = 0; t < S; t++) {
                if (!A[i][t]) continue;
                u32 x = A[i][t];
                for (int j = 0; j < S; j++) C[i][j] += x * B[t][j];
            }
        return C;
    };

    // result vector v: v[b] ways ending with mask b; init = valid masks for row 1
    vector<u32> v(S, 0);
    for (int b = 0; b < S; b++) if (valid[b]) v[b] = 1;

    if (n > 1) {
        // compute T^(n-1)
        vector<vector<u32>> R(S, vector<u32>(S, 0));
        for (int i = 0; i < S; i++) R[i][i] = 1;
        vector<vector<u32>> base = T;
        int e = n - 1;
        while (e) {
            if (e & 1) R = mul(R, base);
            base = mul(base, base);
            e >>= 1;
        }
        vector<u32> nv(S, 0);
        for (int a = 0; a < S; a++)
            if (v[a])
                for (int b = 0; b < S; b++) nv[b] += v[a] * R[a][b];
        v = nv;
    }

    u32 ans = 0;
    for (u32 x : v) ans += x;
    printf("%u\n", ans);
    return 0;
}
