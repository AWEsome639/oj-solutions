#include <bits/stdc++.h>
using namespace std;
struct Pt { double x, y; };
double polygonArea(const vector<Pt>& poly) {
    double s = 0;
    for (size_t i = 0; i < poly.size(); i++) {
        const Pt& a = poly[i]; const Pt& b = poly[(i + 1) % poly.size()];
        s += a.x * b.y - a.y * b.x;
    }
    return fabs(s) * 0.5;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string line;
    bool firstCase = true;
    vector<string> outLines; // collect all cases? print separators dynamically
    // We'll read cases and print with blank line between outputs
    while (true) {
        // read W H skipping empty lines
        double W = 0, H = 0; bool got = false;
        while (getline(cin, line)) {
            string t = line;
            for (size_t i = 0; i < t.size(); i++) if (t[i] == ',') t[i] = ' ';
            stringstream ss(t);
            if (ss >> W >> H) { got = true; break; }
        }
        if (!got) break;
        if (W == 0 && H == 0) break;
        int S = 0;
        while (getline(cin, line)) {
            stringstream ss(line);
            if (ss >> S) break;
        }
        vector<Pt> sites(S);
        for (int i = 0; i < S; i++) {
            double x, y;
            cin >> x >> y;
            sites[i] = (Pt){x, y};
        }
        // consume rest of line after last site to keep getline clean
        getline(cin, line);
        vector<pair<double,int> > res;
        for (int i = 0; i < S; i++) {
            vector<Pt> poly;
            poly.push_back((Pt){0, 0});
            poly.push_back((Pt){W, 0});
            poly.push_back((Pt){W, H});
            poly.push_back((Pt){0, H});
            double ax = sites[i].x, ay = sites[i].y;
            for (int j = 0; j < S && !poly.empty(); j++) {
                if (j == i) continue;
                double bx = sites[j].x, by = sites[j].y;
                double A = 2.0 * (bx - ax);
                double B = 2.0 * (by - ay);
                double C = bx * bx + by * by - ax * ax - ay * ay;
                vector<Pt> np;
                size_t m = poly.size();
                for (size_t k = 0; k < m; k++) {
                    Pt p = poly[k], q = poly[(k + 1) % m];
                    double fp = A * p.x + B * p.y - C;
                    double fq = A * q.x + B * q.y - C;
                    if (fp <= 0) np.push_back(p);
                    if ((fp < 0 && fq > 0) || (fp > 0 && fq < 0)) {
                        double t = fp / (fp - fq);
                        np.push_back((Pt){p.x + t * (q.x - p.x), p.y + t * (q.y - p.y)});
                    }
                }
                poly.swap(np);
            }
            double area = poly.empty() ? 0.0 : polygonArea(poly);
            res.push_back(make_pair(area, i + 1));
        }
        sort(res.begin(), res.end(), [](const pair<double,int>& a, const pair<double,int>& b) {
            if (a.first != b.first) return a.first > b.first;
            return a.second < b.second;
        });
        if (!firstCase) cout << "\n";
        firstCase = false;
        for (size_t i = 0; i < res.size(); i++) {
            char buf1[32], buf2[64];
            snprintf(buf1, sizeof(buf1), "%03d", res[i].second);
            snprintf(buf2, sizeof(buf2), "%14.2f", res[i].first);
            cout << buf1 << " " << buf2 << "\n";
        }
    }
    return 0;
}
