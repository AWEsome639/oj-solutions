// LOJ 2076 "JSOI2016" bomb attack
//
// Model: choose a disk (c, rho), rho <= R.  It must not enter any building
// interior: |c - B_i| >= rho + r_i (touching the boundary is allowed), and it
// kills every enemy e with |c - e| <= rho.  Maximize the killed count.
//
// Candidate disks (standard reduction):
//  A. rho = R and the boundary passes through some enemy x.  The center then
//     lies on the circle of radius R around x.  For a fixed x sweep the angle
//     theta: every other enemy q with |x-q| <= 2R contributes +1 on the arc
//     |theta - dir(x->q)| <= acos(|x-q| / (2R)), every building B contributes
//     a forbidden arc where |c - B| < R + r_B.  The answer for this x is the
//     maximum prefix sum.  O(M(M+N) log(M+N)) overall.
//  B. rho < R.  Such a disk must be tangent to at least two buildings:
//     if it is tangent to only one (say B), move the center by t away from B
//     and increase the radius by t; the tangency point stays fixed and the new
//     disk contains the old one (for any p in the old disk,
//     |p-(c+tu)| <= |p-c| + t <= rho + t), so the covered set never shrinks
//     and rho keeps growing until rho = R or a second building is touched.
//     Disks tangent to a fixed pair of buildings form a one parameter family;
//     moving along it changes the covered set only when an enemy crosses the
//     boundary, so some optimum has an enemy on the boundary too.  Hence
//     enumerate (enemy x, building pair j<k), solve for the circle through x
//     tangent to B_j and B_k, and evaluate it.
//     Solving: |c-x|^2 = rho^2, |c-B_j|^2 = (rho+r_j)^2, |c-B_k|^2 = (rho+r_k)^2.
//     Subtracting the first equation from the other two gives two linear
//     equations in c whose right hand sides are affine in rho, so
//     c = alpha*rho + beta.  Substituting into |c-x|^2 = rho^2 gives a quadratic
//     in rho (at most two solutions).  When x, B_j, B_k are nearly collinear
//     the linear system is singular; fall back to a bisection on rho.
//  Additionally the radius-R disks tangent to two buildings are evaluated
//  directly (they are the corner case of family B that never has an enemy on
//  the boundary).
#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

static const double PI = 3.14159265358979323846;
static const double EPS = 1e-7;
static const int PEN = 4000;  // > M (M <= 1000), marks a forbidden angle

static int N, M;
static double R;
static double BX[16], BY[16], BR[16];
static double EX[1024], EY[1024];
static bool deadEnemy[1024];  // strictly inside a building: can never be hit
static int pot[1024];         // enemies within 2R of x: upper bound, for pruning

struct Ev { double ang; int dlt; };
static Ev evs[4200];
static int ecnt;
static int baseVal;

static bool evCmp(const Ev &a, const Ev &b) {
    if (a.ang != b.ang) return a.ang < b.ang;
    return a.dlt > b.dlt;  // at one angle apply + before -: closed arc ends count
}

static inline double nrm(double a) {
    if (a < 0) { a += 2 * PI; if (a < 0) a += 2 * PI; }
    else if (a >= 2 * PI) { a -= 2 * PI; if (a >= 2 * PI) a -= 2 * PI; }
    return a;
}

// add w to every angle of the arc [a,b] (counter clockwise, may wrap at 0)
static inline void addArc(double a, double b, int w) {
    a = nrm(a); b = nrm(b);
    if (a <= b) {
        evs[ecnt].ang = a; evs[ecnt].dlt = w;  ++ecnt;
        evs[ecnt].ang = b; evs[ecnt].dlt = -w; ++ecnt;
    } else {
        baseVal += w;
        evs[ecnt].ang = b; evs[ecnt].dlt = -w; ++ecnt;
        evs[ecnt].ang = a; evs[ecnt].dlt = w;  ++ecnt;
    }
}

static int best;

static inline void tryCandidate(double cx, double cy, double rho);

// family A: all disks of radius exactly R whose boundary passes enemy x
static void sweepThroughEnemy(int x) {
    if (deadEnemy[x] || pot[x] <= best) return;
    ecnt = 0;
    baseVal = 1;

    for (int j = 0; j < N; ++j) {
        double dx = BX[j] - EX[x], dy = BY[j] - EY[x];
        double d2 = dx * dx + dy * dy;
        double lim = 2 * R + BR[j];
        if (d2 > lim * lim) continue;  // building too far: whole circle is legal
        if (d2 < 1e-18) return;        // center of the circle is a building center
        double D = sqrt(d2);
        double A = R + BR[j];
        double cv = (R * R + d2 - A * A) / (2 * R * D);
        if (cv <= -1.0) {
            // enemy on (or inside) the building boundary.  If exactly on it the
            // only legal center of this family is the far point away from B.
            if (cv >= -1.0 - 1e-12) {
                double px = EX[x] - R * dx / D;
                double py = EY[x] - R * dy / D;
                tryCandidate(px, py, R);
            }
            return;
        }
        if (cv >= 1.0) continue;
        double al = acos(cv);
        double ph = atan2(dy, dx);
        addArc(ph - al, ph + al, -PEN);
    }

    double four = 4 * R * R;
    for (int q = 0; q < M; ++q) {
        if (q == x) continue;
        double dx = EX[q] - EX[x], dy = EY[q] - EY[x];
        double d2 = dx * dx + dy * dy;
        if (d2 > four) continue;
        if (d2 < 1e-18) { baseVal += 1; continue; }  // coincides with x
        double cv = sqrt(d2) / (2 * R);
        if (cv > 1.0) continue;
        double al = acos(cv);
        double ph = atan2(dy, dx);
        addArc(ph - al, ph + al, 1);
    }

    sort(evs, evs + ecnt, evCmp);
    int cur = baseVal;
    if (cur > best) best = cur;
    for (int i = 0; i < ecnt; ++i) {
        cur += evs[i].dlt;
        if (cur > best) best = cur;
    }
}

// intersection of two circles, op selects the branch
static inline bool interCircle(double px, double py, double pr,
                               double qx, double qy, double qr,
                               int op, double &cx, double &cy) {
    double dx = qx - px, dy = qy - py;
    double d2 = dx * dx + dy * dy;
    double d = sqrt(d2);
    if (d < 1e-12) return false;
    if (d > pr + qr + 1e-9) return false;
    if (d < fabs(pr - qr) - 1e-9) return false;
    double a = (pr * pr - qr * qr + d2) / (2 * d);
    double h2 = pr * pr - a * a;
    if (h2 < 0) h2 = 0;
    double h = sqrt(h2);
    double ux = dx / d, uy = dy / d;
    double mx = px + a * ux, my = py + a * uy;
    if (op) { cx = mx - h * uy; cy = my + h * ux; }
    else    { cx = mx + h * uy; cy = my - h * ux; }
    return true;
}

static inline bool validAll(double cx, double cy, double rho) {
    for (int i = 0; i < N; ++i) {
        double dx = cx - BX[i], dy = cy - BY[i];
        double lim = rho + BR[i];
        double lim2 = lim * lim;
        if (dx * dx + dy * dy < lim2 - (1e-7 + 1e-8 * lim2)) return false;
    }
    return true;
}

static inline int countAt(double cx, double cy, double rho) {
    int c = 0;
    double rr = rho * rho;
    for (int i = 0; i < M; ++i) {
        double dx = cx - EX[i], dy = cy - EY[i];
        if (dx * dx + dy * dy <= rr + EPS) ++c;
    }
    return c;
}

static inline void tryCandidate(double cx, double cy, double rho) {
    if (rho < -1e-9 || rho > R + 1e-9) return;
    if (!validAll(cx, cy, rho)) return;
    int c = countAt(cx, cy, rho);
    if (c > best) best = c;
}

// fallback for nearly collinear x, B_j, B_k: bisect the tangency point along
// the family of circles through x tangent to B_j
static void tangentBisect(int x, int j, int k) {
    double Dxj = hypot(EX[x] - BX[j], EY[x] - BY[j]);
    double lo = (Dxj - BR[j]) / 2, hi = R;
    if (lo <= 0 || lo > hi) return;
    for (int op = 0; op < 2; ++op) {
        double l = lo, h = hi, cx = 0, cy = 0;
        for (int it = 0; it < 50; ++it) {
            double mid = 0.5 * (l + h);
            if (!interCircle(EX[x], EY[x], mid, BX[j], BY[j], BR[j] + mid, op, cx, cy)) { l = mid; continue; }
            double dx = cx - BX[k], dy = cy - BY[k];
            double lim = BR[k] + mid;
            if (dx * dx + dy * dy >= lim * lim) l = mid; else h = mid;
        }
        double px, py;
        if (interCircle(EX[x], EY[x], l, BX[j], BY[j], BR[j] + l, op, px, py))
            tryCandidate(px, py, l);
    }
}

// exactly collinear x, B_j, B_k: the two linear equations are dependent, so
// rho is fixed by the consistency condition and c by one line + the circle
static void tangentCollinear(double ux, double uy,
                             double x1, double y1, double r1, double k1,
                             double x2, double y2, double r2, double k2) {
    double a1x = ux - x1, a1y = uy - y1;
    double a2x = ux - x2, a2y = uy - y2;
    double n2 = a1x * a1x + a1y * a1y;
    if (n2 < 1e-18) return;
    double lam = (fabs(a1x) >= fabs(a1y)) ? a2x / a1x : a2y / a1y;
    double den = r2 - lam * r1;
    if (fabs(den) < 1e-15) return;
    double rho = (lam * k1 - k2) / den;
    if (rho < 0 || rho > R + 1e-9) return;
    double P = rho * r1 + k1;
    double d0 = (P - (a1x * ux + a1y * uy)) / n2;
    double c0x = ux + d0 * a1x, c0y = uy + d0 * a1y;
    double h2 = (c0x - ux) * (c0x - ux) + (c0y - uy) * (c0y - uy);
    double t2 = rho * rho - h2;
    if (t2 < 0) t2 = 0;
    double t = sqrt(t2), il = 1.0 / sqrt(n2);
    double px = -a1y * il, py = a1x * il;
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        double cx = c0x + sgn * t * px, cy = c0y + sgn * t * py;
        double e1 = fabs(hypot(cx - x1, cy - y1) - (rho + r1));
        double e2 = fabs(hypot(cx - x2, cy - y2) - (rho + r2));
        if (e1 > 1e-6 * (1 + rho) || e2 > 1e-6 * (1 + rho)) continue;
        tryCandidate(cx, cy, rho);
    }
}

// enemy x lies exactly on the boundary of building (bx,by,rb): every circle
// through x that stays outside that building is tangent at x, so its center is
// x + rho*u with u = unit(x-B).  Requiring tangency to (ox,oy,orr) is linear in rho.
static void tangentAtEnemy(int x, double bx, double by, double rb,
                           double ox, double oy, double orr) {
    (void)rb;
    double ux = EX[x] - bx, uy = EY[x] - by;
    double n = sqrt(ux * ux + uy * uy);
    if (n < 1e-12) return;
    ux /= n; uy /= n;
    double dx = EX[x] - ox, dy = EY[x] - oy;
    double d2 = dx * dx + dy * dy;
    double den = 2 * (ux * dx + uy * dy - orr);
    if (fabs(den) < 1e-15) return;
    double rho = (orr * orr - d2) / den;
    if (rho < 0 || rho > R + 1e-9) return;
    tryCandidate(EX[x] + rho * ux, EY[x] + rho * uy, rho);
}

// family B: circles through enemy x tangent to both B_j and B_k
static void tangentTwoBuildings(int x, int j, int k) {
    if (deadEnemy[x]) return;
    double ux = EX[x], uy = EY[x];
    double x1 = BX[j], y1 = BY[j], r1 = BR[j];
    double x2 = BX[k], y2 = BY[k], r2 = BR[k];
    double a1x = ux - x1, a1y = uy - y1;
    double a2x = ux - x2, a2y = uy - y2;
    double n1 = sqrt(a1x * a1x + a1y * a1y);
    double n2 = sqrt(a2x * a2x + a2y * a2y);
    if (n1 < r1 - 1e-12 || n2 < r2 - 1e-12) return;  // x strictly inside a building
    // x exactly on a building boundary: the circle must be tangent at x
    if (fabs(n1 - r1) < 1e-9) {
        tangentAtEnemy(x, x1, y1, r1, x2, y2, r2);
        return;
    }
    if (fabs(n2 - r2) < 1e-9) {
        tangentAtEnemy(x, x2, y2, r2, x1, y1, r1);
        return;
    }
    double det = a1x * a2y - a1y * a2x;
    double u2 = ux * ux + uy * uy;
    double k1 = (r1 * r1 - (x1 * x1 + y1 * y1) + u2) / 2;
    double k2 = (r2 * r2 - (x2 * x2 + y2 * y2) + u2) / 2;
    if (fabs(det) <= 1e-6 * n1 * n2) {  // nearly collinear: two fallbacks
        tangentCollinear(ux, uy, x1, y1, r1, k1, x2, y2, r2, k2);
        tangentBisect(x, j, k);
        return;
    }
    // c = alpha * rho + beta
    double alx = (r1 * a2y - a1y * r2) / det;
    double bex = (k1 * a2y - a1y * k2) / det;
    double aly = (a1x * r2 - r1 * a2x) / det;
    double bey = (a1x * k2 - k1 * a2x) / det;
    double qx = bex - ux, qy = bey - uy;
    double A = alx * alx + aly * aly - 1;
    double B = 2 * (alx * qx + aly * qy);
    double C = qx * qx + qy * qy;
    double roots[2];
    int got = 0;
    if (fabs(A) < 1e-12) {
        if (fabs(B) > 1e-15) roots[got++] = -C / B;
    } else {
        double disc = B * B - 4 * A * C;
        if (disc < 0) disc = 0;
        double sq = sqrt(disc);
        roots[got++] = (-B - sq) / (2 * A);
        roots[got++] = (-B + sq) / (2 * A);
    }
    for (int t = 0; t < got; ++t) {
        double rho = roots[t];
        if (rho < 0 || rho > R + 1e-9) continue;
        tryCandidate(alx * rho + bex, aly * rho + bey, rho);
    }
}

int main() {
    if (scanf("%d %d %lf", &N, &M, &R) != 3) return 0;
    for (int i = 0; i < N; ++i) scanf("%lf %lf %lf", &BX[i], &BY[i], &BR[i]);
    for (int i = 0; i < M; ++i) scanf("%lf %lf", &EX[i], &EY[i]);

    for (int x = 0; x < M; ++x) {
        deadEnemy[x] = false;
        for (int j = 0; j < N; ++j) {
            double dx = EX[x] - BX[j], dy = EY[x] - BY[j];
            double sr = BR[j] - 1e-9;
            if (dx * dx + dy * dy < sr * sr) { deadEnemy[x] = true; break; }
        }
    }
    for (int x = 0; x < M; ++x) {
        int c = 0;
        double four = 4 * R * R;
        for (int q = 0; q < M; ++q) {
            double dx = EX[q] - EX[x], dy = EY[q] - EY[x];
            if (dx * dx + dy * dy <= four) ++c;
        }
        pot[x] = c;
    }

    best = 0;
    for (int x = 0; x < M; ++x) sweepThroughEnemy(x);

    for (int x = 0; x < M; ++x) {
        if (deadEnemy[x] || pot[x] <= best) continue;
        for (int j = 0; j < N; ++j)
            for (int k = j + 1; k < N; ++k) {
                double dx = BX[j] - BX[k], dy = BY[j] - BY[k];
                double lim = 2 * R + BR[j] + BR[k];
                if (dx * dx + dy * dy > lim * lim) continue;
                tangentTwoBuildings(x, j, k);
            }
    }

    // radius R, tangent to two buildings (no enemy has to be on the boundary)
    for (int j = 0; j < N; ++j)
        for (int k = j + 1; k < N; ++k) {
            for (int op = 0; op < 2; ++op) {
                double cx, cy;
                if (interCircle(BX[j], BY[j], BR[j] + R, BX[k], BY[k], BR[k] + R, op, cx, cy))
                    tryCandidate(cx, cy, R);
            }
        }

    if (best == 0 && M > 0) {  // a tiny disk touching a building kills one enemy
        for (int x = 0; x < M; ++x) if (!deadEnemy[x]) { best = 1; break; }
    }
    printf("%d\n", best);
    return 0;
}
