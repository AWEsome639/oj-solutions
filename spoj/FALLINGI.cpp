#include <bits/stdc++.h>
using namespace std;
struct Disk { double x, y, r; };
struct Obst { double x, y, R; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string line;
    cout << fixed << setprecision(2);
    while (getline(cin, line)) {
        vector<long long> tok;
        { stringstream ss(line); long long v; while (ss >> v) tok.push_back(v); }
        if (tok.empty()) continue;
        if (tok.size() == 1 && tok[0] == 0) break;
        if (tok.size() < 3) continue;
        double w = (double)tok[0];
        int n = (int)tok[1];
        vector<double> d(n);
        for (int i = 0; i < n; i++) d[i] = (double)tok[2 + i];
        vector<Disk> disks;
        double maxTop = 0.0;
        for (int idx = 0; idx < n; idx++) {
            double r = d[idx] / 2.0;
            double xl = r, xr = w - r;
            vector<Obst> obs;
            for (size_t k = 0; k < disks.size(); k++) obs.push_back((Obst){disks[k].x, disks[k].y, r + disks[k].r});
            // critical y values
            vector<double> cy;
            cy.push_back(r);
            double topY = r;
            for (size_t k = 0; k < obs.size(); k++) {
                double yt = obs[k].y + obs[k].R;
                double yb = obs[k].y - obs[k].R;
                cy.push_back(yt); if (yb > r) cy.push_back(yb);
                if (yt > topY) topY = yt;
                // wall intersections
                for (int side = 0; side < 2; side++) {
                    double wx = side == 0 ? xl : xr;
                    double h = fabs(wx - obs[k].x);
                    if (h < obs[k].R) {
                        double dy = sqrt(max(0.0, obs[k].R * obs[k].R - h * h));
                        cy.push_back(obs[k].y + dy);
                        if (obs[k].y - dy > r) cy.push_back(obs[k].y - dy);
                    }
                }
            }
            for (size_t i = 0; i < obs.size(); i++)
                for (size_t j = i + 1; j < obs.size(); j++) {
                    double dx = obs[j].x - obs[i].x, dy = obs[j].y - obs[i].y;
                    double Dc = sqrt(dx * dx + dy * dy);
                    if (Dc < 1e-12) continue;
                    if (Dc >= obs[i].R + obs[j].R - 1e-12) continue;
                    if (Dc <= fabs(obs[i].R - obs[j].R) + 1e-12) continue;
                    double E = (obs[i].R * obs[i].R - obs[j].R * obs[j].R + Dc * Dc) / (2.0 * Dc);
                    double F2 = obs[i].R * obs[i].R - E * E;
                    if (F2 < 0) F2 = 0;
                    double F = sqrt(F2);
                    double yBase = obs[i].y + E * dy / Dc;
                    double yOff = F * dx / Dc;
                    cy.push_back(yBase + yOff);
                    cy.push_back(yBase - yOff);
                }
            double hiY = topY + 1.0;
            cy.push_back(hiY);
            // clean and sort critical y
            vector<double> ys;
            for (size_t i = 0; i < cy.size(); i++) if (cy[i] > r - 1e-9) ys.push_back(max(cy[i], r));
            sort(ys.begin(), ys.end());
            vector<double> uy;
            for (size_t i = 0; i < ys.size(); i++) {
                if (uy.empty() || ys[i] - uy.back() > 1e-9) uy.push_back(ys[i]);
            }
            auto getIntervals = [&](double ym) {
                vector<pair<double,double> > blocked;
                for (size_t k = 0; k < obs.size(); k++) {
                    double dy = ym - obs[k].y;
                    if (fabs(dy) < obs[k].R) {
                        double hw = sqrt(max(0.0, obs[k].R * obs[k].R - dy * dy));
                        double bl = obs[k].x - hw, br = obs[k].x + hw;
                        if (br > xl && bl < xr) blocked.push_back(make_pair(max(bl, xl), min(br, xr)));
                    }
                }
                sort(blocked.begin(), blocked.end());
                vector<pair<double,double> > freeInts;
                double cur = xl;
                for (size_t k = 0; k < blocked.size(); k++) {
                    if (blocked[k].first > cur + 1e-10) freeInts.push_back(make_pair(cur, min(blocked[k].first, xr)));
                    if (blocked[k].second > cur) cur = blocked[k].second;
                    if (cur >= xr) break;
                }
                if (cur < xr - 1e-10) freeInts.push_back(make_pair(cur, xr));
                return freeInts;
            };
            int S = (int)uy.size();
            int slots = max(0, S - 1);
            vector<vector<pair<double,double> > > lowInts(slots), highInts(slots), midInts(slots);
            vector<vector<char> > reach(slots);
            for (int s = 0; s < slots; s++) {
                double y0 = uy[s], y1 = uy[s + 1];
                double h = y1 - y0;
                double delta = min(1e-5, h * 1e-3);
                lowInts[s] = getIntervals(y0 + delta);
                highInts[s] = getIntervals(y1 - delta);
                midInts[s] = getIntervals((y0 + y1) * 0.5);
                reach[s].assign(midInts[s].size(), 0);
            }
            if (slots >= 1) {
                for (size_t i = 0; i < reach[slots - 1].size(); i++) reach[slots - 1][i] = 1;
                for (int s = slots - 2; s >= 0; s--) {
                    for (size_t i = 0; i < reach[s].size(); i++) {
                        // interval i at top of slab s: highInts[s][i] (should exist)
                        if (i >= highInts[s].size()) continue;
                        double a1 = highInts[s][i].first, b1 = highInts[s][i].second;
                        bool ok = false;
                        for (size_t j = 0; j < reach[s + 1].size(); j++) {
                            if (!reach[s + 1][j]) continue;
                            if (j >= lowInts[s + 1].size()) continue;
                            double a2 = lowInts[s + 1][j].first, b2 = lowInts[s + 1][j].second;
                            if (min(b1, b2) - max(a1, a2) > 1e-8) { ok = true; break; }
                        }
                        reach[s][i] = ok ? 1 : 0;
                    }
                }
            }
            auto pointFree = [&](double x, double y) -> bool {
                if (x < xl - 1e-9 || x > xr + 1e-9 || y < r - 1e-9) return false;
                for (size_t k = 0; k < obs.size(); k++) {
                    double dx = x - obs[k].x, dy = y - obs[k].y;
                    if (dx * dx + dy * dy < obs[k].R * obs[k].R - 1e-9) return false;
                }
                return true;
            };
            auto pointReach = [&](double x, double y) -> bool {
                if (!pointFree(x, y)) return false;
                int pos = (int)(upper_bound(uy.begin(), uy.end(), y) - uy.begin()) - 1;
                if (pos < 0) pos = 0;
                if (pos >= slots) pos = slots - 1;
                if (pos < 0) return false;
                vector<pair<double,double> > atY = getIntervals(y);
                for (size_t i = 0; i < atY.size(); i++) {
                    if (x >= atY[i].first - 1e-7 && x <= atY[i].second + 1e-7) {
                        if (i < reach[pos].size() && reach[pos][i]) return true;
                    }
                }
                return false;
            };
            double bestY = 1e100, bestX = 0.0;
            auto consider = [&](double x, double y) {
                if (x < xl - 1e-7 || x > xr + 1e-7) return;
                if (y < r - 1e-7) return;
                if (x < xl) x = xl;
                if (x > xr) x = xr;
                for (size_t k = 0; k < obs.size(); k++) {
                    double dx = x - obs[k].x, dy = y - obs[k].y;
                    if (dx * dx + dy * dy < obs[k].R * obs[k].R - 1e-6) return;
                }
                // reachability: sample nearby free points
                bool ok = false;
                const double eps = 1e-4;
                for (int a = 0; a < 24 && !ok; a++) {
                    double th = a * (2.0 * acos(-1.0)) / 24.0;
                    double qx = x + eps * cos(th), qy = y + eps * sin(th);
                    if (pointFree(qx, qy) && pointReach(qx, qy)) ok = true;
                }
                // also test small shifts vertically up and horizontally
                if (!ok) {
                    if (pointReach(x, y + eps)) ok = true;
                }
                if (!ok) {
                    if (pointReach(x + eps, y + eps)) ok = true;
                    if (pointReach(x - eps, y + eps)) ok = true;
                }
                if (!ok) return;
                if (y < bestY - 1e-9 || (fabs(y - bestY) <= 1e-9 && x < bestX)) {
                    bestY = y; bestX = x;
                }
            };
            // floor: all free intervals, leftmost point of each
            {
                vector<pair<double,double> > blocked;
                for (size_t k = 0; k < obs.size(); k++) {
                    double dy = r - obs[k].y;
                    if (fabs(dy) < obs[k].R) {
                        double hw = sqrt(max(0.0, obs[k].R * obs[k].R - dy * dy));
                        double bl = obs[k].x - hw, br = obs[k].x + hw;
                        if (br > xl && bl < xr) blocked.push_back(make_pair(max(bl, xl), min(br, xr)));
                    }
                }
                sort(blocked.begin(), blocked.end());
                double cur = xl;
                vector<pair<double,double> > freeInts;
                for (size_t k = 0; k < blocked.size(); k++) {
                    if (blocked[k].first > cur + 1e-10) freeInts.push_back(make_pair(cur, min(blocked[k].first, xr)));
                    if (blocked[k].second > cur) cur = blocked[k].second;
                    if (cur >= xr) break;
                }
                if (cur < xr - 1e-10) freeInts.push_back(make_pair(cur, xr));
                for (size_t k = 0; k < freeInts.size(); k++) {
                    double x = freeInts[k].first;
                    consider(x, r);
                }
            }
            // walls
            {
                double y = r;
                for (size_t k = 0; k < obs.size(); k++) {
                    double h = fabs(xl - obs[k].x);
                    if (h < obs[k].R) {
                        double yy = obs[k].y + sqrt(obs[k].R * obs[k].R - h * h);
                        if (yy > y) y = yy;
                    }
                }
                consider(xl, y);
            }
            {
                double y = r;
                for (size_t k = 0; k < obs.size(); k++) {
                    double h = fabs(xr - obs[k].x);
                    if (h < obs[k].R) {
                        double yy = obs[k].y + sqrt(obs[k].R * obs[k].R - h * h);
                        if (yy > y) y = yy;
                    }
                }
                consider(xr, y);
            }
            // disk pairs
            for (size_t i = 0; i < obs.size(); i++)
                for (size_t j = i + 1; j < obs.size(); j++) {
                    double x1 = obs[i].x, y1 = obs[i].y, R1 = obs[i].R;
                    double x2 = obs[j].x, y2 = obs[j].y, R2 = obs[j].R;
                    if (x1 > x2) { swap(x1, x2); swap(y1, y2); swap(R1, R2); }
                    double dx = x2 - x1, dy = y2 - y1;
                    double Dc = sqrt(dx * dx + dy * dy);
                    if (Dc < 1e-12) continue;
                    if (Dc > R1 + R2 - 1e-9) continue;
                    if (Dc < fabs(R1 - R2) + 1e-9) continue;
                    double E = (R1 * R1 - R2 * R2 + Dc * Dc) / (2.0 * Dc);
                    double F2 = R1 * R1 - E * E;
                    if (F2 < 0) F2 = 0;
                    double F = sqrt(F2);
                    double ux = x1 + (E * dx - F * dy) / Dc;
                    double uy = y1 + (F * dx + E * dy) / Dc;
                    consider(ux, uy);
                }
            if (bestY >= 1e90) { bestY = r; bestX = xl; }
            Disk nd; nd.x = bestX; nd.y = bestY; nd.r = r;
            disks.push_back(nd);
            if (bestY + r > maxTop) maxTop = bestY + r;
        }
        cout << maxTop << "\n";
    }
    return 0;
}
