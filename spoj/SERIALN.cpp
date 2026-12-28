#include <bits/stdc++.h>
using namespace std;
struct Seg { long long l, r; char s; long long t; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        while (!line.empty() && (line.front() == ' ' || line.front() == '\t')) line.erase(line.begin());
        if (line == "END") break;
        if (line.empty()) continue;
        string caseName = line;
        vector<Seg> segs;
        while (getline(cin, line)) {
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
            if (line == "0") break;
            if (line.empty()) continue;
            istringstream ss(line);
            long long A, B, T;
            char S;
            ss >> A >> B >> S >> T;
            vector<Seg> ns;
            for (auto &g : segs) {
                if (g.r < A || g.l > B) {
                    ns.push_back(g);
                } else {
                    if (g.l < A) ns.push_back({g.l, A - 1, g.s, g.t});
                    if (g.r > B) ns.push_back({B + 1, g.r, g.s, g.t});
                }
            }
            ns.push_back({A, B, S, T});
            sort(ns.begin(), ns.end(), [](const Seg& a, const Seg& b) { return a.l < b.l; });
            vector<Seg> merged;
            for (auto &g : ns) {
                if (!merged.empty() && merged.back().r + 1 == g.l && merged.back().s == g.s && merged.back().t == g.t) {
                    merged.back().r = g.r;
                } else {
                    merged.push_back(g);
                }
            }
            segs.swap(merged);
        }
        cout << caseName << '\n';
        for (auto &g : segs) cout << g.l << ' ' << g.r << ' ' << g.s << ' ' << g.t << '\n';
    }
    return 0;
}
