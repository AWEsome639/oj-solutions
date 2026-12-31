#include <bits/stdc++.h>
using namespace std;

struct P { double x, y; };

static bool cmpP(const P& a, const P& b) {
  if (a.x != b.x) return a.x < b.x;
  return a.y < b.y;
}

static double crossv(double ax, double ay, double bx, double by) { return ax * by - ay * bx; }

int main() {
  int s;
  if (scanf("%d", &s) != 1) return 0;
  vector<P> pt;
  for (int ci = 1; ci <= s; ci++) {
    int n;
    if (scanf("%d", &n) != 1) break;
    pt.clear();
    pt.resize(n);
    for (int i = 0; i < n; i++) {
      char buf[64];
      if (scanf("%63s", buf) != 1) buf[0] = '0', buf[1] = 0;
      pt[i].x = strtod(buf, 0);
      if (scanf("%63s", buf) != 1) buf[0] = '0', buf[1] = 0;
      pt[i].y = strtod(buf, 0);
    }
    sort(pt.begin(), pt.end(), cmpP);
    vector<P> hull;
    hull.reserve(2 * n);
    // lower
    for (int i = 0; i < n; i++) {
      while (hull.size() >= 2 &&
             crossv(hull[hull.size()-1].x - hull[hull.size()-2].x,
                    hull[hull.size()-1].y - hull[hull.size()-2].y,
                    pt[i].x - hull[hull.size()-2].x,
                    pt[i].y - hull[hull.size()-2].y) <= 1e-12)
        hull.pop_back();
      hull.push_back(pt[i]);
    }
    size_t lower = hull.size();
    for (int i = n - 2; i >= 0; i--) {
      while (hull.size() > lower &&
             crossv(hull[hull.size()-1].x - hull[hull.size()-2].x,
                    hull[hull.size()-1].y - hull[hull.size()-2].y,
                    pt[i].x - hull[hull.size()-2].x,
                    pt[i].y - hull[hull.size()-2].y) <= 1e-12)
        hull.pop_back();
      hull.push_back(pt[i]);
    }
    hull.pop_back();
    int m = (int)hull.size();
    double best = 0.0;
    if (m >= 3) {
      vector<double> ux(m), uy(m), wx(m), wy(m), wEdge(m), wNorm(m);
      for (int i = 0; i < m; i++) {
        const P& a = hull[i];
        const P& b = hull[(i + 1) % m];
        double ex = b.x - a.x, ey = b.y - a.y;
        double len = sqrt(ex * ex + ey * ey);
        ux[i] = ex / len; uy[i] = ey / len;
        wx[i] = -uy[i]; wy[i] = ux[i];
      }
      for (int i = 0; i < m; i++) {
        double mn1 = 1e300, mx1 = -1e300, mn2 = 1e300, mx2 = -1e300;
        for (int k = 0; k < (int)pt.size(); k++) {
          double p1 = pt[k].x * ux[i] + pt[k].y * uy[i];
          double p2 = pt[k].x * wx[i] + pt[k].y * wy[i];
          if (p1 < mn1) mn1 = p1;
          if (p1 > mx1) mx1 = p1;
          if (p2 < mn2) mn2 = p2;
          if (p2 > mx2) mx2 = p2;
        }
        wEdge[i] = mx1 - mn1;
        wNorm[i] = mx2 - mn2;
      }
      best = 1e300;
      for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
          double sn = fabs(crossv(ux[i], uy[i], ux[j], uy[j]));
          if (sn < 1e-9) continue;
          double a2 = wNorm[i] * wNorm[j] / sn;
          if (a2 < best) best = a2;
        }
      }
      if (best >= 1e290) best = 0.0;
      if (best < 0) best = 0.0;
    }
    if (best < 0) best = 0;
    if (best > -0.00000005 && best < 0.0) best = 0.0;
    printf("Swarm %d Parallelogram Area: %.4f\n", ci, best);
  }
  return 0;
}
