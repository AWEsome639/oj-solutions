#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

struct Cir { double x, y, r; };
static const double PI = 3.14159265358979323846264338327950288;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Cir> in;
    for (int i = 0; i < n; ++i) {
        double x, y, r;
        if (scanf("%lf %lf %lf", &x, &y, &r) != 3) break;
        if (r > 1e-12) { Cir c; c.x = x; c.y = y; c.r = r; in.push_back(c); }
    }
    int N = (int)in.size();
    vector<char> dead(N, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N && !dead[i]; ++j) {
            if (i == j) continue;
            double dx = in[j].x - in[i].x, dy = in[j].y - in[i].y;
            double d = sqrt(dx * dx + dy * dy);
            if (d < 1e-12) {
                if (in[j].r > in[i].r + 1e-12 || (fabs(in[j].r - in[i].r) <= 1e-12 && j < i)) dead[i] = 1;
            } else if (d + in[i].r <= in[j].r + 1e-12) {
                dead[i] = 1;
            }
        }
    }
    vector<int> live;
    for (int i = 0; i < N; ++i) if (!dead[i]) live.push_back(i);

    double area = 0.0;
    vector<pair<double,double> > seg, mg, unc;
    for (size_t ii = 0; ii < live.size(); ++ii) {
        int ci = live[ii];
        double cx = in[ci].x, cy = in[ci].y, r = in[ci].r;
        seg.clear();
        for (size_t jj = 0; jj < live.size(); ++jj) {
            int cj = live[jj];
            if (cj == ci) continue;
            double dx = in[cj].x - cx, dy = in[cj].y - cy;
            double d = sqrt(dx * dx + dy * dy);
            double rj = in[cj].r;
            if (d < 1e-12) continue;
            if (d >= r + rj) continue;
            double a = atan2(dy, dx);
            double cosv = (d * d + r * r - rj * rj) / (2.0 * d * r);
            if (cosv > 1.0) cosv = 1.0;
            if (cosv < -1.0) cosv = -1.0;
            double al = acos(cosv);
            double l = a - al, rr2 = a + al;
            while (l < 0.0) { l += 2.0 * PI; rr2 += 2.0 * PI; }
            if (rr2 <= 2.0 * PI + 1e-15) {
                if (l > 2.0 * PI) l = 2.0 * PI;
                seg.push_back(make_pair(l, rr2));
            } else {
                seg.push_back(make_pair(l, 2.0 * PI));
                seg.push_back(make_pair(0.0, rr2 - 2.0 * PI));
            }
        }
        sort(seg.begin(), seg.end());
        mg.clear();
        for (size_t s = 0; s < seg.size(); ++s) {
            if (!mg.empty() && seg[s].first <= mg.back().second + 1e-12) {
                if (seg[s].second > mg.back().second) mg.back().second = seg[s].second;
            } else mg.push_back(seg[s]);
        }
        unc.clear();
        double cur = 0.0;
        for (size_t s = 0; s < mg.size(); ++s) {
            if (mg[s].first - cur > 1e-12) unc.push_back(make_pair(cur, mg[s].first));
            if (mg[s].second > cur) cur = mg[s].second;
        }
        if (2.0 * PI - cur > 1e-12) unc.push_back(make_pair(cur, 2.0 * PI));
        for (size_t u = 0; u < unc.size(); ++u) {
            double t1 = unc[u].first, t2 = unc[u].second;
            area += 0.5 * (r * r * (t2 - t1) + r * (cx * (sin(t2) - sin(t1)) - cy * (cos(t2) - cos(t1))));
        }
    }
    printf("%.3f\n", area);
    return 0;
}
