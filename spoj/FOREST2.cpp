#include <bits/stdc++.h>
using namespace std;
static const double PI = acos(-1.0);
static const double TAU = 2.0 * PI;
struct Circle { double x, y, r, dist, phi, beta, start, len; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cout << fixed << setprecision(3);
    while (cin >> n) {
        if (n == 0) break;
        vector<Circle> c(n);
        for (int i = 0; i < n; i++) {
            long long xi, yi, ri;
            cin >> xi >> yi >> ri;
            c[i].x = xi; c[i].y = yi; c[i].r = ri;
            c[i].dist = sqrt((double)xi * xi + (double)yi * yi);
            c[i].phi = atan2(c[i].y, c[i].x);
            if (c[i].phi < 0) c[i].phi += TAU;
            double ratio = c[i].r / c[i].dist;
            if (ratio > 1.0) ratio = 1.0;
            c[i].beta = asin(ratio);
            c[i].len = 2.0 * c[i].beta;
            c[i].start = c[i].phi - c[i].beta;
            c[i].start = fmod(c[i].start, TAU);
            if (c[i].start < 0) c[i].start += TAU;
        }
        double best = -1.0;
        for (int i = 0; i < n; i++) {
            vector<pair<double,double> > blocks;
            double Li = c[i].len;
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                double delta = c[j].phi - c[i].start;
                delta = fmod(delta, TAU); if (delta < 0) delta += TAU;
                double lj = delta - c[j].beta;
                double rj = delta + c[j].beta;
                for (int k = -2; k <= 2; k++) {
                    double l = lj + k * TAU;
                    double r = rj + k * TAU;
                    double ol = max(0.0, l);
                    double orr = min(Li, r);
                    if (orr <= ol + 1e-14) continue;
                    double mid = (ol + orr) * 0.5;
                    double ang = c[i].start + mid;
                    double ux = cos(ang), uy = sin(ang);
                    auto firstHit = [&](const Circle& cc) -> double {
                        double proj = cc.x * ux + cc.y * uy;
                        double perp2 = cc.dist * cc.dist - proj * proj;
                        double inner = cc.r * cc.r - perp2;
                        if (inner < 0) inner = 0;
                        return proj - sqrt(inner);
                    };
                    double ti = firstHit(c[i]);
                    double tj = firstHit(c[j]);
                    if (tj < ti) blocks.push_back(make_pair(ol, orr));
                }
            }
            sort(blocks.begin(), blocks.end());
            double covered = 0.0;
            for (size_t k = 0; k < blocks.size(); k++) {
                if (blocks[k].first > covered + 1e-11) break;
                if (blocks[k].second > covered) covered = blocks[k].second;
            }
            bool visible = (covered < Li - 1e-10);
            if (visible) {
                double closest = c[i].dist - c[i].r;
                if (closest > best) best = closest;
            }
        }
        if (best < 0) best = 0;
        cout << best << "\n";
    }
    return 0;
}
