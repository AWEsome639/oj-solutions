#include <bits/stdc++.h>
using namespace std;

struct Idea {
    int a[6], b[6];
};

// One DP pass over items in their current order, keeping only positions
// x,y in [-B,B].  The DP never invents a solution (sound); it can only miss
// one whose partial sums leave the box (incomplete).
static bool runTrial(int n, int p, const vector<Idea>& ideas, int tL, int tG, int B) {
    const int W = 2 * B + 1;
    const int stride = W + 2;
    const int origin = B + 1;
    const uint64_t mask = (W >= 64) ? ~0ULL : ((uint64_t(1) << W) - 1);

    const size_t total = (size_t)p * p * stride;
    vector<uint64_t> cur(total, 0), nxt(total, 0);
    cur[origin] = 1ULL << B;

    for (int i = 1; i <= n; ++i) {
        fill(nxt.begin(), nxt.end(), 0);
        const Idea& id = ideas[i - 1];

        int fromL[6][100], fromG[6][100];
        for (int d = 0; d < 6; ++d) {
            int da = id.a[d], db = id.b[d];
            for (int v = 0; v < p; ++v) {
                int l = v - da;
                if (l < 0) l += p;
                if (l >= p) l -= p;
                int g = v - db;
                if (g < 0) g += p;
                if (g >= p) g -= p;
                fromL[d][v] = l;
                fromG[d][v] = g;
            }
        }

        int radius = B;
        if (i < radius) radius = i;
        if (n - i < radius) radius = n - i;
        int left = origin - radius;
        int right = origin + radius;

        for (int l = 0; l < p; ++l) {
            for (int g = 0; g < p; ++g) {
                const uint64_t* src[6];
                for (int d = 0; d < 6; ++d) {
                    size_t base = (size_t(fromL[d][l]) * p + fromG[d][g]) * stride;
                    src[d] = cur.data() + base;
                }
                uint64_t* dst = nxt.data() + (size_t(l) * p + g) * stride;
                for (int x = left; x <= right; ++x) {
                    uint64_t v =
                        (src[0][x] << 1)        // top-left     ( 0,+1)
                        | src[1][x + 1]         // left         (-1, 0)
                        | (src[2][x + 1] >> 1)  // bottom-left  (-1,-1)
                        | (src[3][x] >> 1)      // bottom-right ( 0,-1)
                        | src[4][x - 1]         // right        (+1, 0)
                        | (src[5][x - 1] << 1);// top-right    (+1,+1)
                    dst[x] = v & mask;
                }
            }
        }
        cur.swap(nxt);
    }

    const size_t ans = (size_t(tL) * p + tG) * stride + origin;
    return ((cur[ans] >> B) & 1ULL) != 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    if (!(cin >> n >> p)) return 0;
    vector<Idea> ideas(n);
    for (int i = 0; i < n; ++i) {
        for (int d = 0; d < 6; ++d) {
            cin >> ideas[i].a[d] >> ideas[i].b[d];
            ideas[i].a[d] %= p;
            ideas[i].b[d] %= p;
            if (ideas[i].a[d] < 0) ideas[i].a[d] += p;
            if (ideas[i].b[d] < 0) ideas[i].b[d] += p;
        }
    }
    int tL, tG;
    cin >> tL >> tG;
    tL %= p; if (tL < 0) tL += p;
    tG %= p; if (tG < 0) tG += p;

    bool ok = false;
    if (n <= 63) {
        // B = n/2 covers every position that can still return to origin:
        // exact, no randomness needed.
        ok = runTrial(n, p, ideas, tL, tG, n / 2);
    } else {
        // B = 31 (>= 3*sqrt(n)): a random permutation of any zero-sum step
        // sequence stays inside the box w.h.p.; repeat a few times.
        uint64_t seed = (uint64_t)chrono::steady_clock::now().time_since_epoch().count();
        seed ^= (uint64_t)random_device{}() << 32;
        seed ^= (uint64_t)(uintptr_t)&ideas * 0x9e3779b97f4a7c15ULL;
        mt19937_64 rng(seed);
        const int B = 31;
        for (int trial = 0; trial < 2 && !ok; ++trial) {
            shuffle(ideas.begin(), ideas.end(), rng);
            ok = runTrial(n, p, ideas, tL, tG, B);
        }
    }

    cout << (ok ? "Chaotic Evil\n" : "Not a true problem setter\n");
    return 0;
}
