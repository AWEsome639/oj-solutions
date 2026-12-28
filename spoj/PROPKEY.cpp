#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

struct RowBits {
    vector<ull> w;
    bool nonempty = false;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int R, C;
        cin >> R >> C;
        vector<string> key(R);
        for (int i = 0; i < R; ++i) cin >> key[i];
        int D, W;
        cin >> D >> W;
        vector<string> lock(D);
        for (int i = 0; i < D; ++i) cin >> lock[i];

        if (C > W) {
            cout << "The key falls to depth 0.\n";
            continue;
        }

        // key row masks, up to 2 words (C <= 100)
        struct KRow { int i; ull k0, k1; };
        vector<KRow> active;
        for (int i = 0; i < R; ++i) {
            ull k0 = 0, k1 = 0;
            for (int j = 0; j < C; ++j) {
                if (key[i][j] == '#') {
                    if (j < 64) k0 |= 1ULL << j;
                    else k1 |= 1ULL << (j - 64);
                }
            }
            if (k0 || k1) active.push_back({i, k0, k1});
        }

        int LW = (W + 63) / 64;
        vector<RowBits> rows(D);
        for (int i = 0; i < D; ++i) {
            rows[i].w.assign(LW, 0);
            for (int j = 0; j < W; ++j) {
                if (lock[i][j] == '#') {
                    rows[i].w[j >> 6] |= 1ULL << (j & 63);
                    rows[i].nonempty = true;
                }
            }
        }

        int maxOff = W - C;
        ull mask0 = (C >= 64) ? ~0ULL : ((1ULL << C) - 1ULL);
        ull mask1 = 0;
        if (C > 64) {
            int rem = C - 64;
            mask1 = (rem >= 64) ? ~0ULL : ((1ULL << rem) - 1ULL);
        }

        auto collides = [&](int d, int off) -> bool {
            int wi = off >> 6;
            int sh = off & 63;
            for (const auto &kr : active) {
                int lj = d - R + kr.i; // 0-based lock row
                if (lj < 0 || lj >= D) continue;
                const RowBits &rb = rows[lj];
                if (!rb.nonempty) continue;
                ull lo = rb.w[wi] >> sh;
                if (sh && wi + 1 < LW) lo |= rb.w[wi + 1] << (64 - sh);
                if (kr.k0 && (kr.k0 & (lo & mask0))) return true;
                if (C > 64) {
                    ull hi = 0;
                    if (wi + 1 < LW) hi = rb.w[wi + 1] >> sh;
                    if (sh && wi + 2 < LW) hi |= rb.w[wi + 2] << (64 - sh);
                    if (kr.k1 && (kr.k1 & (hi & mask1))) return true;
                }
            }
            return false;
        };

        vector<char> prev(maxOff + 1, 1), valid(maxOff + 1), cur(maxOff + 1);
        int bestDepth = 0;
        bool canFall = false;

        for (int d = 1; d <= D + R; ++d) {
            for (int off = 0; off <= maxOff; ++off)
                valid[off] = !collides(d, off);

            bool anySeed = false;
            for (int off = 0; off <= maxOff; ++off) {
                cur[off] = (prev[off] && valid[off]) ? 1 : 0;
                if (cur[off]) anySeed = true;
            }
            if (!anySeed) break;

            // horizontal closure inside each maximal valid segment
            int i = 0;
            while (i <= maxOff) {
                if (!valid[i]) { ++i; continue; }
                int j = i;
                while (j <= maxOff && valid[j]) ++j;
                bool hasSeed = false;
                for (int k = i; k < j; ++k) if (cur[k]) { hasSeed = true; break; }
                if (hasSeed) {
                    for (int k = i; k < j; ++k) cur[k] = 1;
                }
                i = j;
            }

            bool any = false;
            for (int off = 0; off <= maxOff; ++off) if (cur[off]) { any = true; break; }
            if (any) {
                bestDepth = d;
                if (d == D + R) { canFall = true; break; }
            }
            prev.swap(cur);
        }

        if (canFall) cout << "The key can fall through.\n";
        else cout << "The key falls to depth " << bestDepth << ".\n";
    }
    return 0;
}
