// SPOJ ROLLBALL - The Rolling Ball
// Solid ball radius R rolls without slipping inside a fixed cone (tip down),
// half-angle u (degrees). Center travels a horizontal circle of radius l > R.
// For the fastest possible orbit, the contact points trace a circle on the ball;
// output its radius rounded to the nearest integer.
//
// Direction of the ball's angular velocity in the fastest-orbit limit:
//   wx = 2.5 * l * sin(u) * cos(u)
//   wz = -l - cos(u) - 2.5 * l * sin(u)^2
// Cosine of the angle between the contact normal and the angular velocity:
//   c = (wx*cos(u) - wz*sin(u)) / hypot(wx, wz)
// Contact-circle radius = R * sqrt(1 - c^2), rounded half-up to an integer.
//
// O(1) per query, long double for precision / stable rounding. Read until EOF.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long double PI = acosl(-1.0L);
    long double l, R, u;
    while (cin >> l >> R >> u) {
        long double ur = u * PI / 180.0L;
        long double s = sinl(ur), cu = cosl(ur);

        long double wx = 2.5L * l * s * cu;
        long double wz = -l - cu - 2.5L * l * s * s;

        long double denom = hypotl(wx, wz);   // > 0 since l>0 and 0<u<90 => wx>0
        long double c = (wx * cu - wz * s) / denom;

        long double t = 1.0L - c * c;
        if (t < 0.0L) t = 0.0L;               // guard tiny negative from rounding
        long double val = R * sqrtl(t);

        long long ans = (long long)floorl(val + 0.5L);  // round half-up
        cout << ans << '\n';
    }
    return 0;
}