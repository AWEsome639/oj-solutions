#include <bits/stdc++.h>
using namespace std;
struct Car { int orig, cur, parked; };
static bool isBlank(const string &s) {
    for (char c : s) if (c != ' ' && c != '\t' && c != '\r') return false;
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    // read first non-empty line with number of datasets
    int T = 0;
    while (getline(cin, line)) {
        if (!isBlank(line)) { T = atoi(line.c_str()); break; }
    }
    vector<string> lines;
    while (getline(cin, line)) lines.push_back(line);
    size_t idx = 0;
    for (int ds = 0; ds < T; ++ds) {
        // skip blank lines before dataset
        while (idx < lines.size() && isBlank(lines[idx])) idx++;
        vector<int> init;
        bool got99 = false;
        while (idx < lines.size() && !got99) {
            stringstream ss(lines[idx++]);
            int v;
            while (ss >> v) {
                if (v == 99) { got99 = true; break; }
                init.push_back(v);
            }
        }
        vector<int> vacate;
        while (idx < lines.size()) {
            if (isBlank(lines[idx])) { idx++; break; }
            stringstream ss(lines[idx++]);
            int v; bool stop = false;
            while (ss >> v) {
                if (v == 99) { stop = true; break; }
                vacate.push_back(v);
            }
            if (stop) break;
        }
        vector<Car> cars;
        for (int p : init) cars.push_back({p, p, -1});
        vector<int> waiting;
        for (int i = 0; i < (int)cars.size(); ++i) waiting.push_back(i);
        for (int p : vacate) {
            if (waiting.empty()) continue;
            int bestPos = -1, bestD = 1000;
            for (int pos = 0; pos < (int)waiting.size(); ++pos) {
                int id = waiting[pos];
                int d = (p - cars[id].cur + 20) % 20;
                if (d == 0) { bestPos = pos; bestD = 0; break; }
                if (d < bestD) { bestD = d; bestPos = pos; }
            }
            if (bestPos == -1) continue;
            int id = waiting[bestPos];
            cars[id].parked = p;
            waiting.erase(waiting.begin() + bestPos);
            if (bestD > 0) {
                for (int id2 : waiting) {
                    cars[id2].cur = ((cars[id2].cur - 1 + bestD) % 20) + 1;
                }
            }
        }
        if (ds > 0) cout << "\n";
        for (const auto &c : cars) {
            if (c.parked != -1) cout << "Original position " << c.orig << " parked in " << c.parked << "\n";
            else cout << "Original position " << c.orig << " did not park\n";
        }
    }
    return 0;
}
