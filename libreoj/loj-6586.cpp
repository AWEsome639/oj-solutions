#include <bits/stdc++.h>
using namespace std;

int p, h;
vector<vector<long long>> sc;
vector<vector<long long>> pref;
vector<long long> totalRaw;

long long totalAt(int i, long long l) {
    const vector<long long> &s = sc[i];
    int k = upper_bound(s.begin(), s.end(), l) - s.begin();
    return pref[i][k] + l * (h - k);
}

int main() {
    scanf("%d %d", &p, &h);
    sc.assign(p, vector<long long>(h));
    pref.assign(p, vector<long long>(h + 1, 0));
    set<long long> vals;
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < h; j++) {
            scanf("%lld", &sc[i][j]);
            vals.insert(sc[i][j]);
        }
        sort(sc[i].begin(), sc[i].end());
        for (int j = 0; j < h; j++) pref[i][j + 1] = pref[i][j] + sc[i][j];
        totalRaw.push_back(pref[i][h]);
    }

    vector<int> best(p, p + 1);

    auto evaluate = [&](long long l, bool uncapped) {
        vector<long long> T(p);
        for (int i = 0; i < p; i++) T[i] = uncapped ? totalRaw[i] : totalAt(i, l);
        vector<long long> sorted = T;
        sort(sorted.begin(), sorted.end());
        for (int i = 0; i < p; i++) {
            int rank = upper_bound(sorted.begin(), sorted.end(), T[i]) - sorted.begin();
            best[i] = min(best[i], rank);
        }
    };

    for (long long v : vals) evaluate(v, false);
    evaluate(0, true);

    for (int i = 0; i < p; i++) printf("%d\n", best[i]);
    return 0;
}
// Time: O(D*p*log p), Memory: O(p*h)
