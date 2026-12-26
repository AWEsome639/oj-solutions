#include <bits/stdc++.h>
using namespace std;

// ABC307 C: paste A and B without rotation anywhere on an infinite sheet, then cut
// an HX x WX window. All black cells of A and B must lie inside the cut-out and
// their union must equal X. Fix the cut-out to be the coordinates [0,HX) x [0,WX):
// each sheet's translation is legal iff all its black cells land in the window.
// Enumerate those legal translations for A and B (at most 10*10 each) and compare
// the union of their black cells with X.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int HA, WA, HB, WB, HX, WX;
    if (!(cin >> HA >> WA)) return 0;
    vector<string> A(HA);
    for (int i = 0; i < HA; ++i) cin >> A[i];
    cin >> HB >> WB;
    vector<string> B(HB);
    for (int i = 0; i < HB; ++i) cin >> B[i];
    cin >> HX >> WX;
    vector<string> X(HX);
    for (int i = 0; i < HX; ++i) cin >> X[i];

    auto cells = [](const vector<string>& g) {
        vector<pair<int,int>> v;
        for (int i = 0; i < (int)g.size(); ++i)
            for (int j = 0; j < (int)g[0].size(); ++j)
                if (g[i][j] == '#') v.push_back({i, j});
        return v;
    };
    vector<pair<int,int>> ca = cells(A), cb = cells(B);
    auto bbox = [](const vector<pair<int,int>>& v) {
        int r0 = v[0].first, r1 = v[0].first, c0 = v[0].second, c1 = v[0].second;
        for (auto& p : v) {
            r0 = min(r0, p.first); r1 = max(r1, p.first);
            c0 = min(c0, p.second); c1 = max(c1, p.second);
        }
        return array<int,4>{r0, r1, c0, c1};
    };
    auto ba = bbox(ca), bb = bbox(cb);
    // Legal translations dr,dc: for all black (r,c), 0 <= r+dr < HX and 0 <= c+dc < WX.
    for (int dra = -ba[0]; dra <= HX - 1 - ba[1]; ++dra) {
        for (int dca = -ba[2]; dca <= WX - 1 - ba[3]; ++dca) {
            for (int drb = -bb[0]; drb <= HX - 1 - bb[1]; ++drb) {
                for (int dcb = -bb[2]; dcb <= WX - 1 - bb[3]; ++dcb) {
                    vector<string> cur(HX, string(WX, '.'));
                    for (auto& p : ca) cur[p.first + dra][p.second + dca] = '#';
                    for (auto& p : cb) cur[p.first + drb][p.second + dcb] = '#';
                    if (cur == X) { cout << "Yes\n"; return 0; }
                }
            }
        }
    }
    cout << "No\n";
    return 0;
}
