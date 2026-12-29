#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
static const ld EPS = 1e-12L;
enum Lim { LIM_ZERO, LIM_INF_POS, LIM_INF_NEG, LIM_NONLIMIT };
static Lim classifyCoord(ld lam, ld w, ld sublam, ld subw, ld tol) {
    if (fabsl(w) > tol) {
        if (lam > 1.0L + EPS) return w > 0 ? LIM_INF_POS : LIM_INF_NEG;
        if (lam < -1.0L - EPS) return LIM_NONLIMIT;
        // |lam| near 1 or <1 shouldn't reach here for hi; handle
        if (fabsl(lam) < 1.0L - EPS) return LIM_ZERO;
        return LIM_NONLIMIT; // lam ~ +-1
    }
    // dominant coeff zero -> sub term
    if (fabsl(subw) <= tol) return LIM_ZERO;
    if (sublam > 1.0L + EPS) return subw > 0 ? LIM_INF_POS : LIM_INF_NEG;
    if (sublam < -1.0L - EPS) return LIM_NONLIMIT;
    if (fabsl(sublam) < 1.0L - EPS) return LIM_ZERO;
    if (sublam > 0) return LIM_NONLIMIT; // finite nonzero constant
    return LIM_NONLIMIT; // -1 oscillates
}
static int mapSigns(Lim h, Lim f) {
    if (h == LIM_INF_POS && f == LIM_INF_POS) return 4;
    if (h == LIM_INF_NEG && f == LIM_INF_NEG) return 3;
    if (h == LIM_INF_NEG && f == LIM_INF_POS) return 1;
    if (h == LIM_INF_POS && f == LIM_INF_NEG) return 2;
    return 5;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    const char *msg[6] = {
        "Ecological balance will develop.",
        "Hares will die out while foxes will overgrow.",
        "Hares will overgrow while foxes will die out.",
        "Both hares and foxes will die out.",
        "Both hares and foxes will overgrow.",
        "Chaos will develop."
    };
    while (N--) {
        ld a, b, c, d, h0, f0;
        cin >> a >> b >> c >> d >> h0 >> f0;
        if (h0 == 0.0L && f0 == 0.0L) { cout << msg[0] << '\n'; continue; }
        ld h1 = a * h0 - b * f0;
        ld f1 = d * h0 + c * f0;
        ld T = a + c;
        ld D = a * c + b * d;
        ld disc = T * T - 4.0L * D;
        ld scale = T * T + fabsl(4.0L * D) + 1.0L;
        int res = 5;
        if (disc < -1e-14L * scale) {
            // complex conjugate eigenvalues, modulus^2 = D
            if (D < 1.0L - 1e-13L) res = 0; else res = 5;
        } else if (fabsl(disc) <= 1e-14L * scale) {
            // repeated eigenvalue lam = T/2
            ld lam = T / 2.0L;
            ld wh = h1 - lam * h0;
            ld wf = f1 - lam * f0;
            ld tolw = 1e-12L * (fabsl(h0) + fabsl(f0) + fabsl(h1) + fabsl(f1) + fabsl(lam) * (fabsl(h0) + fabsl(f0)) + 1.0L);
            if (fabsl(lam) < 1.0L - 1e-13L) res = 0;
            else if (fabsl(lam) <= 1.0L + 1e-13L) {
                if (lam > 0) {
                    // lam ~ 1: v_y = v0 + y*w
                    if (fabsl(wh) <= tolw && fabsl(wf) <= tolw) res = 5;
                    else {
                        auto coord = [&](ld w, ld v0) -> Lim {
                            if (fabsl(w) > tolw) return w > 0 ? LIM_INF_POS : LIM_INF_NEG;
                            if (fabsl(v0) > tolw) return LIM_NONLIMIT; // finite nonzero
                            return LIM_ZERO;
                        };
                        Lim lh = coord(wh, h0), lf = coord(wf, f0);
                        res = mapSigns(lh, lf);
                    }
                } else res = 5;
            } else {
                if (lam < 0) res = 5;
                else {
                    auto coord = [&](ld w, ld v0) -> Lim {
                        if (fabsl(w) > tolw) return w > 0 ? LIM_INF_POS : LIM_INF_NEG;
                        if (fabsl(v0) > tolw) return v0 > 0 ? LIM_INF_POS : LIM_INF_NEG;
                        return LIM_ZERO;
                    };
                    Lim lh = coord(wh, h0), lf = coord(wf, f0);
                    res = mapSigns(lh, lf);
                }
            }
        } else {
            ld sd = sqrtl(disc);
            ld l1 = (T + sd) / 2.0L;
            ld l2 = (T - sd) / 2.0L;
            ld m1 = fabsl(l1), m2 = fabsl(l2);
            if (fabsl(m1 - m2) <= 1e-12L * max((ld)1.0L, max(m1, m2))) {
                // equal modulus: l2 = -l1, T=0; use lam=sqrt(-D) essentially l1>0
                ld lam = (m1 > m2 ? l1 : l2);
                ld lam2 = lam * lam;
                if (lam2 < 1.0L - 1e-13L) res = 0;
                else if (lam2 <= 1.0L + 1e-13L) res = 5;
                else {
                    // even subsequence sign = sign(v0), odd = sign(M v0)
                    auto sgn = [&](ld x, ld ref) -> int {
                        if (fabsl(x) <= 1e-12L * (ref + 1.0L)) return 0;
                        return x > 0 ? 1 : -1;
                    };
                    ld ref = fabsl(h0) + fabsl(f0) + fabsl(h1) + fabsl(f1) + 1.0L;
                    int seh = sgn(h0, ref), sef = sgn(f0, ref);
                    int soh = sgn(h1, ref), sof = sgn(f1, ref);
                    if (seh != 0 && sef != 0 && seh == soh && sef == sof) {
                        Lim lh = seh > 0 ? LIM_INF_POS : LIM_INF_NEG;
                        Lim lf = sef > 0 ? LIM_INF_POS : LIM_INF_NEG;
                        res = mapSigns(lh, lf);
                    } else res = 5;
                }
            } else {
                ld hi, lo;
                bool hiIsL1 = (m1 > m2);
                hi = hiIsL1 ? l1 : l2;
                lo = hiIsL1 ? l2 : l1;
                ld denom = hi - lo;
                ld wh = (h1 - lo * h0) / denom;
                ld wf = (f1 - lo * f0) / denom;
                ld wlh = (hi * h0 - h1) / denom;
                ld wlf = (hi * f0 - f1) / denom;
                ld tolw = 1e-12L * (fabsl(h0) + fabsl(f0) + fabsl(h1) + fabsl(f1) + fabsl(hi) * (fabsl(h0) + fabsl(f0)) + 1.0L);
                ld tolwl = tolw;
                if (fabsl(wh) <= tolw && fabsl(wf) <= tolw) {
                    // active dominant coefficient is zero: v_y is purely lambda_lo^y * w_lo
                    hi = lo;
                    wh = wlh; wf = wlf;
                    wlh = 0.0L; wlf = 0.0L;
                    lo = 0.0L;
                }
                ld ahi = fabsl(hi);
                if (ahi < 1.0L - 1e-13L) {
                    res = 0;
                } else if (ahi <= 1.0L + 1e-13L) {
                    res = 5;
                } else {
                    Lim lh = classifyCoord(hi, wh, lo, wlh, tolw);
                    Lim lf = classifyCoord(hi, wf, lo, wlf, tolw);
                    if (lh == LIM_ZERO && lf == LIM_ZERO) res = 0;
                    else res = mapSigns(lh, lf);
                }
                (void)tolwl;
            }
        }
        cout << msg[res] << '\n';
    }
    return 0;
}
