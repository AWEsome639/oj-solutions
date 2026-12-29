#include <bits/stdc++.h>
using namespace std;
struct Section {
    bool isFerry;
    double len;       // km for road
    double dur;       // minutes for ferry
    vector<double> dep; // departure minute offsets in hour
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tc = 0;
    while (true) {
        string tok;
        if (!(cin >> tok)) break;
        int s = atoi(tok.c_str());
        if (s == 0) break;
        vector<Section> secs;
        secs.reserve(s);
        for (int i = 0; i < s; i++) {
            string a, b, type;
            cin >> a >> b >> type;
            Section sec; sec.isFerry = (type == "ferry"); sec.len = 0; sec.dur = 0;
            if (sec.isFerry) {
                int D, f;
                cin >> D >> f;
                sec.dur = D;
                sec.dep.resize(f);
                for (int k = 0; k < f; k++) cin >> sec.dep[k];
            } else {
                int L;
                cin >> L;
                sec.len = L;
            }
            secs.push_back(sec);
        }
        // earliest arrival at 80 km/h: time in seconds
        double t = 0;
        for (auto &sc : secs) {
            if (!sc.isFerry) {
                t += sc.len * 45.0; // 1 km at 80 km/h = 45 s
            } else {
                double hour = floor(t / 3600.0 + 1e-12);
                double best = -1;
                for (double d : sc.dep) {
                    double cand = hour * 3600.0 + d * 60.0;
                    if (cand < t - 1e-9) cand += 3600.0;
                    if (best < 0 || cand < best) best = cand;
                }
                t = best + sc.dur * 60.0;
            }
        }
        double T = t;
        auto feasible = [&](double v) -> bool {
            // v in km/h; v > 0 if any road
            double cur = 0;
            const double EPS = 1e-7;
            for (auto &sc : secs) {
                if (!sc.isFerry) {
                    cur += sc.len * 3600.0 / v;
                } else {
                    double hour = floor(cur / 3600.0 + 1e-12);
                    double best = -1;
                    for (double d : sc.dep) {
                        double cand = hour * 3600.0 + d * 60.0;
                        if (cand < cur - EPS) cand += 3600.0;
                        if (best < 0 || cand < best) best = cand;
                    }
                    cur = best + sc.dur * 60.0;
                }
                if (cur > T + 1e-6) return false;
            }
            return cur <= T + 1e-6;
        };
        bool hasRoad = false;
        for (auto &sc : secs) if (!sc.isFerry) hasRoad = true;
        double ansV = 0;
        if (hasRoad) {
            double lo = 0, hi = 80;
            if (!feasible(80)) { hi = 80; }
            for (int it = 0; it < 100; it++) {
                double mid = (lo + hi) / 2;
                if (feasible(mid)) hi = mid; else lo = mid;
            }
            ansV = hi;
        }
        long long total = llround(T);
        int hh = (int)(total / 3600);
        int mm = (int)((total % 3600) / 60);
        int ss = (int)(total % 60);
        char buf[256];
        snprintf(buf, sizeof(buf), "Test Case %d: %02d:%02d:%02d %.2f", ++tc, hh, mm, ss, ansV);
        cout << buf << "\n\n";
    }
    return 0;
}
