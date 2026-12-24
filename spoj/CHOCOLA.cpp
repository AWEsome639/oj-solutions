#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int m, n;
        scanf("%d %d", &m, &n);
        vector<pair<int, int>> cuts;
        for (int i = 0; i < m - 1; ++i) { int x; scanf("%d", &x); cuts.push_back({x, 0}); }
        for (int i = 0; i < n - 1; ++i) { int y; scanf("%d", &y); cuts.push_back({y, 1}); }
        sort(cuts.begin(), cuts.end(), [](const pair<int,int>&a, const pair<int,int>&b){ return a.first > b.first; });
        ll hSeg = 1, vSeg = 1; // number of horizontal/vertical segments currently
        ll cost = 0;
        for (auto &c : cuts) {
            if (c.second == 0) { // vertical cut
                cost += (ll)c.first * hSeg;
                ++vSeg;
            } else { // horizontal cut
                cost += (ll)c.first * vSeg;
                ++hSeg;
            }
        }
        out += to_string(cost);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
