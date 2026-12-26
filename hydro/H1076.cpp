#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

static ld R, TX, TY, PX, PY;
static const ld PI = acosl(-1.0L);

struct Info {
    ld miss, projT, t1, projIn, crossIn, projP, crossP, lenWT2;
};

static inline Info eval(ld th) {
    Info in;
    ld ux = cosl(th), uy = sinl(th);
    ld b = PX * ux + PY * uy;
    ld c = PX * PX + PY * PY - R * R;
    ld disc = b * b - c;
    if (disc < 0) disc = 0;
    in.t1 = -b + sqrtl(disc);
    ld Wx = PX + in.t1 * ux, Wy = PY + in.t1 * uy;
    ld nx = Wx / R, ny = Wy / R;
    ld dot = ux * nx + uy * ny;
    ld ox = ux - 2 * dot * nx, oy = uy - 2 * dot * ny;
    ld dx = TX - Wx, dy = TY - Wy;
    in.miss = dx * oy - dy * ox;
    in.projT = dx * ox + dy * oy;
    in.projIn = (TX - PX) * ux + (TY - PY) * uy;
    in.crossIn = (TX - PX) * uy - (TY - PY) * ux;
    ld ex = PX - Wx, ey = PY - Wy;
    in.projP = ex * dx + ey * dy;
    in.crossP = ex * dy - ey * dx;
    in.lenWT2 = dx * dx + dy * dy;
    return in;
}

static inline ld missOnly(ld th) { return eval(th).miss; }

static bool validAt(ld th, ld& outMiss) {
    Info in = eval(th);
    outMiss = in.miss;
    ld scale = R * R + 1.0L;
    if (fabsl(in.miss) > 1e-8L * scale) return false;
    if (in.projT <= 0) return false;
    // target hit before reflection (on segment P->W)
    {
        ld len = sqrtl((TX - PX) * (TX - PX) + (TY - PY) * (TY - PY)) * in.t1 + 1e-12L;
        if (fabsl(in.crossIn) <= 1e-10L * len) {
            if (in.projIn > 1e-10L && in.projIn < in.t1 - 1e-10L) return false;
        }
    }
    // shooter hit after reflection before target (P on segment W->T)
    {
        ld len = sqrtl(in.lenWT2);
        if (fabsl(in.crossP) <= 1e-10L * len * len + 1e-14L) {
            if (in.projP > 1e-10L && in.projP < in.lenWT2 - 1e-10L) return false;
        }
    }
    return true;
}

int main() {
    long long rIn, xIn, yIn, pIn, qIn;
    if (scanf("%lld %lld %lld %lld %lld", &rIn, &xIn, &yIn, &pIn, &qIn) != 5) return 0;
    R = (ld)rIn; TX = (ld)xIn; TY = (ld)yIn; PX = (ld)pIn; PY = (ld)qIn;

    const int N = 200000;
    vector<ld> miss(N + 1);
    for (int i = 0; i <= N; i++) {
        ld th = 2 * PI * i / N;
        miss[i] = missOnly(th);
    }
    ld bestTh = 0, bestMiss = 1e100L;
    bool found = false;
    auto tryCand = [&](ld th) {
        ld m;
        if (!validAt(th, m)) return;
        // normalize to [0, 2pi)
        ld two = 2 * PI;
        th = fmodl(th, two);
        if (th < 0) th += two;
        if (!found || fabsl(m) < fabsl(bestMiss)) {
            found = true; bestTh = th; bestMiss = m;
        }
    };
    // direct zero / sign changes / local minima
    for (int i = 0; i <= N; i++) {
        ld th = 2 * PI * i / N;
        if (fabsl(miss[i]) < 1e-12L * (R * R + 1.0L)) tryCand(th);
        if (i < N && ((miss[i] < 0) != (miss[i + 1] < 0))) {
            ld a = th, b = 2 * PI * (i + 1) / N;
            ld fa = miss[i];
            for (int it = 0; it < 90; it++) {
                ld m = (a + b) * 0.5L;
                ld fm = missOnly(m);
                if ((fa < 0) == (fm < 0)) { a = m; fa = fm; } else b = m;
            }
            tryCand((a + b) * 0.5L);
        }
        if (i > 0 && i < N && fabsl(miss[i]) <= fabsl(miss[i - 1]) && fabsl(miss[i]) <= fabsl(miss[i + 1])) {
            if (fabsl(miss[i]) < 1e-2L * (R * R + 1.0L)) {
                // golden section minimization of |miss| around local minimum
                ld a = 2 * PI * (i - 1) / N, b = 2 * PI * (i + 1) / N;
                const ld gr = (sqrtl(5.0L) - 1.0L) / 2;
                ld x1 = b - gr * (b - a), x2 = a + gr * (b - a);
                ld f1 = fabsl(missOnly(x1)), f2 = fabsl(missOnly(x2));
                for (int it = 0; it < 110; it++) {
                    if (f1 < f2) { b = x2; x2 = x1; f2 = f1; x1 = b - gr * (b - a); f1 = fabsl(missOnly(x1)); }
                    else { a = x1; x1 = x2; f1 = f2; x2 = a + gr * (b - a); f2 = fabsl(missOnly(x2)); }
                }
                tryCand((a + b) * 0.5L);
            }
        }
    }
    if (!found) {
        printf("-1\n");
    } else {
        printf("%.12Lf\n", bestTh);
    }
    return 0;
}
