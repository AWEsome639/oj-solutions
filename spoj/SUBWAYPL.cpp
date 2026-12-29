#include <bits/stdc++.h>
using namespace std;
static const double TAU = 2.0 * acos(-1.0);
struct Arc { double l, r; };
bool contains(const Arc& a, double p) {
    if (a.l <= a.r) return p >= a.l - 1e-12 && p <= a.r + 1e-12;
    return p >= a.l - 1e-12 || p <= a.r + 1e-12;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; double d;
        cin >> n >> d;
        vector<Arc> arcs;
        for (int i = 0; i < n; i++) {
            double x, y;
            cin >> x >> y;
            double r = sqrt(x * x + y * y);
            if (r <= d + 1e-12) continue;
            double ratio = d / r;
            if (ratio > 1.0) ratio = 1.0;
            if (ratio < -1.0) ratio = -1.0;
            double alpha = asin(ratio);
            double phi = atan2(y, x);
            if (phi < 0) phi += TAU;
            if (phi >= TAU) phi -= TAU;
            double l = phi - alpha;
            double rr = phi + alpha;
            l = fmod(l, TAU); if (l < 0) l += TAU;
            rr = fmod(rr, TAU); if (rr < 0) rr += TAU;
            Arc a; a.l = l; a.r = rr;
            arcs.push_back(a);
        }
        int m = (int)arcs.size();
        if (m == 0) { cout << 0 << "\n"; continue; }
        int best = m;
        for (int first = 0; first < m; first++) {
            double p = arcs[first].r;
            vector<pair<double,double> > rem;
            for (int i = 0; i < m; i++) {
                if (contains(arcs[i], p)) continue;
                double l = arcs[i].l - p;
                double r = arcs[i].r - p;
                while (l < 0) { l += TAU; r += TAU; }
                while (l >= TAU) { l -= TAU; r -= TAU; }
                if (r < l) r += TAU;
                rem.push_back(make_pair(r, l));
            }
            sort(rem.begin(), rem.end());
            int cnt = 1;
            double cur = -1e100;
            for (size_t i = 0; i < rem.size(); i++) {
                if (cur > -1e90 && rem[i].second <= cur + 1e-12) continue;
                cur = rem[i].first;
                cnt++;
            }
            if (cnt < best) best = cnt;
        }
        cout << best << "\n";
    }
    return 0;
}
