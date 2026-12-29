#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
typedef long double ld;
const ld EPS = 1e-6L;
const ld INF = 1e100L;

struct V3 {
    ld x, y, z;
};
static V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static V3 operator*(V3 a, ld k) { return {a.x * k, a.y * k, a.z * k}; }
static ld dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static ld norm(V3 a) { return sqrtl(dot(a, a)); }

// Region in (t, rho) coordinates relative to S and unit axis u:
//   t >= t0,   rho >= 0,   s * t * sinA + rho * cosA <= C
// with sinA > 0, cosA > 0, s = +1 or -1.
struct Region {
    ld t0, sinA, cosA, C;
    int s;
    ld rhoMax;   // radius at t = t0, equal to ra * cosA
    ld tmax;     // finite only when s = +1: C / sinA, else INF
};

// Distance from point (tC, rhoC) to the convex region above.
static ld distToRegion(const Region &R, ld tC, ld rhoC) {
    ld g = R.s * tC * R.sinA + rhoC * R.cosA;
    if (tC >= R.t0 - 1e-12L && g <= R.C + 1e-12L) return 0.0L;
    ld best = INF;
    // 1) axis edge: rho = 0, t in [t0, tmax]
    ld ta;
    if (R.s > 0) {
        ta = min(max(tC, R.t0), R.tmax);
    } else {
        ta = max(tC, R.t0);
    }
    {
        ld d1 = tC - ta, d2 = rhoC;
        best = min(best, d1 * d1 + d2 * d2);
    }
    // 2) bottom edge: t = t0, rho in [0, rhoMax]
    {
        ld rr = min(max(rhoC, (ld)0.0L), R.rhoMax);
        ld d1 = tC - R.t0, d2 = rhoC - rr;
        best = min(best, d1 * d1 + d2 * d2);
    }
    // 3) slanted edge: n . (t, rho) = C, n = (s*sinA, cosA), unit normal
    {
        ld v = g - R.C; // signed distance to line (positive outside half-plane)
        ld tf = tC - v * (R.s * R.sinA);
        bool ok = true;
        if (tf < R.t0) ok = false;
        if (R.s > 0 && tf > R.tmax) ok = false;
        if (ok) {
            best = min(best, v * v);
        } else {
            // nearest endpoint of the slanted edge
            ld tt, rr;
            if (tf < R.t0) { tt = R.t0; rr = R.rhoMax; }
            else { tt = R.tmax; rr = 0.0L; }
            ld d1 = tC - tt, d2 = rhoC - rr;
            best = min(best, d1 * d1 + d2 * d2);
        }
    }
    return sqrtl(best);
}

static bool ballIntersects(const Region &R, ld tC, ld rhoC, ld rb) {
    return distToRegion(R, tC, rhoC) <= rb + EPS;
}

static bool ballContained(const Region &R, ld tC, ld rhoC, ld rb) {
    ld g = R.s * tC * R.sinA + rhoC * R.cosA;
    if (tC - rb < R.t0 - EPS) return false;
    if (g + rb > R.C + EPS) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        long long xs, ys, zs, rs;
        if (!(cin >> xs)) break;
        if (xs == -1) break;
        cin >> ys >> zs >> rs;
        long long x1, y1, z1, r1;
        cin >> x1 >> y1 >> z1 >> r1;
        long long x2, y2, z2, r2;
        cin >> x2 >> y2 >> z2 >> r2;

        V3 S{(ld)xs, (ld)ys, (ld)zs};
        V3 A{(ld)x1, (ld)y1, (ld)z1};
        V3 B{(ld)x2, (ld)y2, (ld)z2};
        ld R = (ld)rs, ra = (ld)r1, rb = (ld)r2;

        ll dx = x1 - xs, dy = y1 - ys, dz = z1 - zs;
        lll d2i = (lll)dx * dx + (lll)dy * dy + (lll)dz * dz;
        ld d2 = (ld)d2i;
        ld d = sqrtl(d2);
        V3 u = (A - S) * (1.0L / d);
        V3 relB = B - S;
        ld tC = dot(relB, u);
        V3 perpVec = relB - u * tC;
        ld rhoC = norm(perpVec);

        bool uInter = false, uCont = false, pInter = false, pCont = false;

        // ----- penumbra (inner tangent cone, truncated by tangent plane t >= t0) -----
        {
            ld sum = R + ra;
            lll diffi = d2i - (lll)sum * (lll)sum;
            if (diffi < 0) diffi = 0;
            ld sinA = sum / d;
            ld cosA = sqrtl((ld)diffi) / d;
            lll numi = d2i - (lll)r1 * (lll)(rs + r1);
            ld t0 = (ld)numi / d;
            Region reg;
            reg.t0 = t0;
            reg.sinA = sinA;
            reg.cosA = cosA;
            reg.C = -R;
            reg.s = -1;
            reg.rhoMax = ra * cosA;
            reg.tmax = INF;
            pInter = ballIntersects(reg, tC, rhoC, rb);
            pCont = ballContained(reg, tC, rhoC, rb);
        }

        // ----- umbra -----
        if (rs == r1) {
            // equal radii: semi-infinite cylinder rho <= ra, t >= d
            ld dt = max((ld)0.0L, d - tC);
            ld dp = max((ld)0.0L, rhoC - ra);
            ld dist = sqrtl(dt * dt + dp * dp);
            uInter = (dist <= rb + EPS);
            uCont = (tC - rb >= d - EPS) && (rhoC + rb <= ra + EPS);
        } else if (rs > r1) {
            ld dif = R - ra;
            lll diffi = d2i - (lll)(rs - r1) * (lll)(rs - r1);
            if (diffi < 0) diffi = 0;
            ld sinA = dif / d;
            ld cosA = sqrtl((ld)diffi) / d;
            lll numi = d2i + (lll)r1 * (lll)(rs - r1);
            ld t0 = (ld)numi / d;
            Region reg;
            reg.t0 = t0;
            reg.sinA = sinA;
            reg.cosA = cosA;
            reg.C = R;
            reg.s = 1;
            reg.rhoMax = ra * cosA;
            reg.tmax = R / sinA;
            uInter = ballIntersects(reg, tC, rhoC, rb);
            uCont = ballContained(reg, tC, rhoC, rb);
        } else {
            ld dif = ra - R;
            lll diffi = d2i - (lll)(r1 - rs) * (lll)(r1 - rs);
            if (diffi < 0) diffi = 0;
            ld sinA = dif / d;
            ld cosA = sqrtl((ld)diffi) / d;
            lll numi = d2i - (lll)r1 * (lll)(r1 - rs);
            ld t0 = (ld)numi / d;
            Region reg;
            reg.t0 = t0;
            reg.sinA = sinA;
            reg.cosA = cosA;
            reg.C = R;
            reg.s = -1;
            reg.rhoMax = ra * cosA;
            reg.tmax = INF;
            uInter = ballIntersects(reg, tC, rhoC, rb);
            uCont = ballContained(reg, tC, rhoC, rb);
        }

        if (uCont) cout << "Entire total solar eclipse\n";
        else if (uInter) cout << "Part total solar eclipse\n";
        else if (pCont) cout << "Entire partial solar eclipse\n";
        else if (pInter) cout << "Part partial solar eclipse\n";
        else cout << "No solar eclipse\n";
    }
    return 0;
}
