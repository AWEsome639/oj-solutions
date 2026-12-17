#include <bits/stdc++.h>
using namespace std;
typedef double ld;
static const ld PI = acos(-1.0);

int n;
ld R;
vector<ld> rho, phi;

struct Arc { ld L; ld width; }; // angular allowed [L, L+width], width < 2pi; full flagged separately
vector<Arc> arcs;
vector<int> fullFlag;

// --- per-delta Hall check data (sqrt decomposition over a = 0..n-1) ---
static int valArr[205];
static int blockLazy[16];
static int blockMax[16];
static int B, nb;

inline void initBlocks(int n_) {
    B = 16;
    nb = (n_ + B - 1) / B;
    for (int a = 0; a < n_; a++) valArr[a] = a;
    for (int b = 0; b < nb; b++) {
        blockLazy[b] = 0;
        int mx = INT_MIN;
        for (int a = b * B; a < n_ && a < (b + 1) * B; a++) mx = max(mx, valArr[a]);
        blockMax[b] = mx;
    }
}
// add +1 to prefix [0, L] (L in [0, n-1]); global add handled outside? we'll include global in queries
inline void addPrefix(int n_, int L) {
    int b0 = L / B;
    for (int b = 0; b < b0; b++) blockLazy[b]++;
    int end = min(n_ - 1, (b0 + 1) * B - 1);
    for (int a = b0 * B; a <= L; a++) valArr[a]++;
    int mx = INT_MIN;
    for (int a = b0 * B; a <= end; a++) mx = max(mx, valArr[a]);
    blockMax[b0] = mx;
}
inline int queryPrefix(int n_, int r) {
    int b0 = r / B;
    int mx = INT_MIN;
    for (int b = 0; b < b0; b++) mx = max(mx, blockMax[b] + blockLazy[b]);
    for (int a = b0 * B; a <= r; a++) mx = max(mx, valArr[a] + blockLazy[b0]);
    return mx;
}
inline int querySuffix(int n_, int l) {
    int b0 = l / B;
    int mx = INT_MIN;
    int end = min(n_ - 1, (b0 + 1) * B - 1);
    for (int a = l; a <= end; a++) mx = max(mx, valArr[a] + blockLazy[b0]);
    for (int b = b0 + 1; b < nb; b++) mx = max(mx, blockMax[b] + blockLazy[b]);
    return mx;
}

// returns true if exists delta feasible
bool feasible(ld T) {
    arcs.clear(); fullFlag.clear();
    ld w = 2 * PI / n;
    vector<ld> cand;
    int nonFull = 0;
    for (int i = 0; i < n; i++) {
        if (rho[i] < 1e-15) {
            if (R <= T + 1e-12) { fullFlag.push_back(1); arcs.push_back({0, 0}); }
            else return false;
            continue;
        }
        ld dif = fabsl(rho[i] - R);
        if (T < dif - 1e-15) return false;
        if (T >= rho[i] + R - 1e-15) { fullFlag.push_back(1); arcs.push_back({0, 0}); continue; }
        // robust half-angle: sin(alpha) = sqrt((T^2-(rho-R)^2)((rho+R)^2-T^2)) / (2 rho R)
        ld t2 = T * T;
        ld s1 = t2 - dif * dif; if (s1 < 0) s1 = 0;
        ld s2 = (rho[i] + R) * (rho[i] + R) - t2; if (s2 < 0) s2 = 0;
        ld sn = sqrtl(s1 * s2);
        ld cs = rho[i] * rho[i] + R * R - t2;
        ld alpha = atan2l(sn, cs);
        ld L = phi[i] - alpha;
        ld width = 2 * alpha;
        // if width close to 2pi (alpha close pi), still want events? c<=-1+... caught; width<2pi
        arcs.push_back({L, width});
        fullFlag.push_back(0);
        nonFull++;
        ld a1 = fmod(L, w); if (a1 < 0) a1 += w;
        ld a2 = fmod(L + width, w); if (a2 < 0) a2 += w;
        cand.push_back(a1); cand.push_back(a2);
    }
    if (nonFull == 0) return true;
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end(), [](ld a, ld b) { return fabsl(a - b) < 1e-14; }), cand.end());
    // bucket copies by r' (max b = 2n-3)
    // use static vectors
    static vector<int> bucket[405];
    int maxB = 2 * n - 3;
    for (int b = 0; b <= maxB; b++) bucket[b].clear();
    for (ld delta : cand) {
        bool ok = true;
        // compute intervals
        for (int b = 0; b <= maxB; b++) bucket[b].clear();
        for (int i = 0; i < n; i++) {
            if (fullFlag[i]) continue;
            ld base = (arcs[i].L - delta) / w;
            ld hi = base + arcs[i].width / w;
            long long jlo = (long long)ceill(base - 1e-10);
            long long jhi = (long long)floorl(hi + 1e-10);
            long long len = jhi - jlo + 1;
            if (len <= 0) { ok = false; break; }
            if (len >= n) continue; // universal for this delta
            int s = (int)(((jlo % n) + n) % n);
            int lenI = (int)len;
            // copy1: [s, s+lenI-1]
            int r1 = s + lenI - 1;
            if (r1 <= maxB) bucket[r1].push_back(s);
            int s2 = s + n, r2 = s2 + lenI - 1;
            if (r2 <= maxB) bucket[r2].push_back(n - 1); // limit n-1 (all a)
        }
        if (!ok) continue;
        initBlocks(n);
        bool feasibleDelta = true;
        for (int b = 0; b <= maxB; b++) {
            for (int Llim : bucket[b]) {
                if (Llim >= n - 1) {
                    // add +1 to all a: do via each block lazy (nb <= 13)
                    for (int bb = 0; bb < nb; bb++) blockLazy[bb]++;
                } else {
                    addPrefix(n, Llim);
                }
            }
            int mx;
            if (b <= n - 2) mx = queryPrefix(n, b);
            else mx = querySuffix(n, b - n + 2);
            if (mx > b + 1) { feasibleDelta = false; break; }
        }
        if (feasibleDelta) return true;
    }
    return false;
}

int main() {
    if (scanf("%d %lf", &n, &R) != 2) return 0;
    rho.resize(n); phi.resize(n);
    ld maxRho = 0;
    for (int i = 0; i < n; i++) {
        double x, y;
        scanf("%lf %lf", &x, &y);
        rho[i] = hypot(x, y);
        phi[i] = atan2(y, x);
        maxRho = max(maxRho, rho[i]);
    }
    if (R < 1e-15) { // degenerate circle: all target points at origin
        printf("%.8f\n", (double)maxRho);
        return 0;
    }
    ld lo = 0, hi = R + maxRho + 1e-9;
    for (int it = 0; it < 36; it++) {
        ld mid = (lo + hi) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid;
    }
    printf("%.8f\n", hi);
    return 0;
}
