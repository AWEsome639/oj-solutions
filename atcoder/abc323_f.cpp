#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

static inline ll sign(ll v) { return v > 0 ? 1 : (v < 0 ? -1 : 0); }

int main() {
    ll XA, YA, XB, YB, XC, YC;
    if (scanf("%lld %lld %lld %lld %lld %lld", &XA, &YA, &XB, &YB, &XC, &YC) != 6) return 0;
    ll dx = XC - XB, dy = YC - YB;

    // cost for Takahashi to walk from A to P=(px,py), where P is adjacent to B.
    // detour of 2 is needed exactly when A lies beyond B on the opposite side of P,
    // i.e. A-B is a positive multiple of the unit step from B toward A side.
    auto startCost = [&](ll px, ll py, ll ux, ll uy) -> ll {
        ll vx = XA - XB, vy = YA - YB;
        ll d = llabs(XA - px) + llabs(YA - py);
        // dir from B to P is (-ux,-uy) where (ux,uy) is push direction
        bool blockedCollinear = false;
        if (ux != 0) blockedCollinear = (vy == 0 && vx * ux > 0);
        else blockedCollinear = (vx == 0 && vy * uy > 0);
        if (blockedCollinear) d += 2;
        return d;
    };

    if (dx == 0 && dy == 0) { printf("0\n"); return 0; }

    ll best = INF;
    if (dy == 0) {
        ll sx = sign(dx);
        ll p1 = startCost(XB - sx, YB, sx, 0) + llabs(dx);
        best = min(best, p1);
    } else if (dx == 0) {
        ll sy = sign(dy);
        ll p2 = startCost(XB, YB - sy, 0, sy) + llabs(dy);
        best = min(best, p2);
    } else {
        ll sx = sign(dx), sy = sign(dy);
        // push along x first, then y
        ll c1 = startCost(XB - sx, YB, sx, 0) + llabs(dx) + 2 + llabs(dy);
        // push along y first, then x
        ll c2 = startCost(XB, YB - sy, 0, sy) + llabs(dy) + 2 + llabs(dx);
        best = min(c1, c2);
    }
    printf("%lld\n", best);
    return 0;
}
