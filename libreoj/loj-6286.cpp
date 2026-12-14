#include <bits/stdc++.h>
using namespace std;
// LOJ 6286 幽幽子吃西瓜
//
// Top view: the cut removes the pie slice (wedge) between the two vertical
// half-planes at polar angles a and b; the rest of the sphere is what Yuyuko
// sees.  She looks along the polar axis (angle 0) at right angles, so the front
// view is the parallel projection onto a plane through the vertical axis.
// Only the two flat cut faces are red.  A face point p with polar angle th is
// seen iff no material lies in front of it; folding the two faces together the
// picture reduces to a one-dimensional angular problem on the "visible" arcs
//   (0,90)   -- the half of the projection that shows the face at angle b,
//   (180,360)-- the half that shows the face at angle a,
// where a band (lo,hi) of a face with outward tilt |sin| contributes
//   (pi R^2/2) * (sin hi - sin lo)  to the red area,
// and a full half of the silhouette contributes (pi R^2/2)*sin 90.
// Both sides are accumulated in the same units, and the answer is red/total.
//
// The four cases below are the position of the wedge with respect to the two
// coordinate half-planes; "f" handles the half that lies in (0,180) after the
// wedge is reflected (b -> 180-b etc.), so only sines of 0..180 are needed.
static double S(int x) { return sin((double)x * (3.14159265358979323846 / 180.0)); }
static double tot, red;
static void f(int a, int b) {           // a <= b is the reflected wedge end
    if (a <= b) {
        tot += S(min(max(a, 180 - b), 90));
        if (a < 180 - b) red += S(b) - S(a);
    } else {
        tot += S(min(min(a, 180 - b), 90));
        red += S(b);
    }
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int t = 0; t < T; t++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) break;
        tot = red = 0.0;
        if (a < b) {
            if (a < 180 && b < 180)            { f(a, b); tot += 1.0; }
            else if (a < 180 && b >= 180)      { f(a, 180); f(360 - b, 180); }
            else if (a >= 180 && b >= 180)     { f(360 - b, 360 - a); tot += 1.0; }
        } else {
            if (a < 180 && b < 180)            f(a, b);
            if (a >= 180 && b < 180)           { f(0, b); f(0, 360 - a); }
            else if (a >= 180 && b >= 180)     f(360 - b, 360 - a);
        }
        double pct = red * 100.0 / tot;
        printf("%.1f%%\n", pct);
    }
    return 0;
}
