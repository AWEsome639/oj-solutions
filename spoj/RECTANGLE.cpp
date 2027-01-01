#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L, U;
    if (!(cin >> L >> U)) return 0;

    struct P { int w, h; };
    vector<P> all;

    for (int w = L; w <= U; ++w)
        for (int h = w; h <= U; ++h)
            all.push_back({w, h});

    int maxA = U * U;
    vector<vector<P>> byArea(maxA + 1);
    vector<vector<P>> byPeri(2 * (U + U) + 1);

    for (const auto& p : all) {
        int a = p.w * p.h;
        int pr = 2 * (p.w + p.h);
        byArea[a].push_back(p);
        byPeri[pr].push_back(p);
    }

    vector<char> areaMulti(maxA + 1, 0);
    for (int a = 0; a <= maxA; ++a)
        if (byArea[a].size() >= 2) areaMulti[a] = 1;

    // Step 2: Pat knew Avery did not know beforehand:
    // every pair with this perimeter has a non-unique area globally.
    vector<char> goodPeri(2 * (U + U) + 1, 0);
    for (int pr = 0; pr <= 2 * (U + U); ++pr) {
        if (byPeri[pr].empty()) continue;
        bool ok = true;
        for (const auto& p : byPeri[pr]) {
            if (!areaMulti[p.w * p.h]) { ok = false; break; }
        }
        goodPeri[pr] = ok;
    }

    // C2: keep only pairs whose perimeter is good.
    vector<P> c2;
    for (const auto& p : all)
        if (goodPeri[2 * (p.w + p.h)]) c2.push_back(p);

    // Step 3: Avery now knows: area unique within C2.
    vector<int> area2Count(maxA + 1, 0);
    for (const auto& p : c2) area2Count[p.w * p.h]++;

    vector<P> c3;
    for (const auto& p : c2)
        if (area2Count[p.w * p.h] == 1) c3.push_back(p);

    // Step 4: Pat now knows: perimeter unique within C3.
    vector<int> peri3Count(2 * (U + U) + 1, 0);
    for (const auto& p : c3) peri3Count[2 * (p.w + p.h)]++;

    vector<P> ans;
    for (const auto& p : c3)
        if (peri3Count[2 * (p.w + p.h)] == 1) ans.push_back(p);

    sort(ans.begin(), ans.end(), [](const P& x, const P& y) {
        if (x.w != y.w) return x.w < y.w;
        return x.h < y.h;
    });

    for (const auto& p : ans) cout << p.w << ' ' << p.h << '\n';
    return 0;
}
