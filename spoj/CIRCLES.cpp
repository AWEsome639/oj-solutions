#include <bits/stdc++.h>
using namespace std;

struct Circle {
    double x, y, r;
};

int M;
vector<Circle> circles;
vector<bool> active;

int maxStab(const vector<int>& idx) {
    int K = (int)idx.size();
    if (K == 0) return 0;
    if (K == 1) return 1;
    int best = 1;
    const double PI = acos(-1.0);
    const double TWO_PI = 2.0 * PI;
    const double EPS = 1e-12;

    for (int ii = 0; ii < K; ++ii) {
        int i = idx[ii];
        double xi = circles[i].x, yi = circles[i].y, ri = circles[i].r;
        vector<pair<double, double>> intervals;
        for (int jj = 0; jj < K; ++jj) {
            if (jj == ii) continue;
            int j = idx[jj];
            double xj = circles[j].x, yj = circles[j].y, rj = circles[j].r;
            double dx = xj - xi, dy = yj - yi;
            double L = hypot(dx, dy);
            if (L <= ri + rj + EPS) continue; // should not happen due no common points
            double phi = atan2(dy, dx);
            double a = (-rj - ri) / L;
            double b = (rj - ri) / L;
            if (a < -1.0) a = -1.0;
            if (b > 1.0) b = 1.0;
            if (a > b) swap(a, b);
            double u1 = acos(b);
            double u2 = acos(a);
            if (u1 < 0) u1 = 0;
            if (u2 > PI) u2 = PI;
            if (u2 - u1 < EPS) continue;
            double s1 = phi + u1;
            double e1 = phi + u2;
            double s2 = phi - u2;
            double e2 = phi - u1;
            auto norm = [&](double x) {
                x = fmod(x, TWO_PI);
                if (x < 0) x += TWO_PI;
                return x;
            };
            s1 = norm(s1); e1 = norm(e1);
            s2 = norm(s2); e2 = norm(e2);
            if (s1 < e1) intervals.push_back({s1, e1});
            else {
                intervals.push_back({s1, TWO_PI});
                intervals.push_back({0.0, e1});
            }
            if (s2 < e2) intervals.push_back({s2, e2});
            else {
                intervals.push_back({s2, TWO_PI});
                intervals.push_back({0.0, e2});
            }
        }
        if (intervals.empty()) {
            best = max(best, 1);
            continue;
        }
        vector<double> pts;
        for (auto& iv : intervals) {
            pts.push_back(iv.first);
            pts.push_back(iv.second);
        }
        sort(pts.begin(), pts.end());
        pts.erase(unique(pts.begin(), pts.end(), [&](double a, double b){ return fabs(a-b) < EPS; }), pts.end());
        double start = 0.0;
        if (pts.size() >= 2) {
            double maxgap = -1.0;
            for (size_t k = 0; k < pts.size(); ++k) {
                double gap = pts[(k+1)%pts.size()] - pts[k];
                if (gap < 0) gap += TWO_PI;
                if (gap > maxgap) {
                    maxgap = gap;
                    start = pts[k] + gap * 0.5;
                    if (start >= TWO_PI) start -= TWO_PI;
                }
            }
        }
        // compute initial active count at start angle directly
        auto countAt = [&](double theta) {
            int cnt = 0;
            double cs = cos(theta), sn = sin(theta);
            for (int jj = 0; jj < K; ++jj) {
                if (jj == ii) continue;
                int j = idx[jj];
                double dx = circles[j].x - xi, dy = circles[j].y - yi;
                double val = dx * cs + dy * sn + ri;
                if (val > -circles[j].r + 1e-12 && val <= circles[j].r + 1e-12) cnt++;
            }
            return cnt;
        };
        int cur = countAt(start);
        best = max(best, 1 + cur);
        vector<pair<double,int>> ev;
        for (auto& iv : intervals) {
            ev.push_back({iv.first, 1});
            ev.push_back({iv.second, -1});
        }
        // rotate events relative to start into [0, TWO_PI)
        for (auto& e : ev) {
            double r = e.first - start;
            if (r < 0) r += TWO_PI;
            if (r >= TWO_PI) r -= TWO_PI;
            e.first = r;
        }
        sort(ev.begin(), ev.end(), [&](const pair<double,int>& a, const pair<double,int>& b){
            if (fabs(a.first - b.first) > 1e-10) return a.first < b.first;
            return a.second > b.second;
        });
        for (size_t k = 0; k < ev.size(); ) {
            size_t j = k;
            while (j < ev.size() && fabs(ev[j].first - ev[k].first) <= 1e-10) {
                cur += ev[j].second;
                ++j;
            }
            best = max(best, 1 + cur);
            k = j;
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> M;
    circles.reserve(M+1);
    active.assign(M+1, false);
    int id = 1;
    for (int e = 0; e < M; ++e) {
        int type;
        cin >> type;
        if (type == 1) {
            double x, y, r;
            cin >> x >> y >> r;
            circles.push_back({x, y, r});
            active[id] = true;
            id++;
        } else if (type == 2) {
            int i;
            cin >> i;
            active[i] = false;
        } else {
            vector<int> idx;
            for (int k = 1; k < id; ++k) {
                if (active[k]) idx.push_back(k - 1);
            }
            cout << maxStab(idx) << "\n";
        }
    }
    return 0;
}
