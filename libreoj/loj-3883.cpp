#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        map<int,int> o, e;
        for (int i = 1; i <= n; i++) {
            int x;
            scanf("%d", &x);
            if (i & 1) o[x]++;
            else e[x]++;
        }
        // best two by odd-position count
        vector<pair<int,int>> vo, ve;
        for (auto &p : o) vo.push_back({p.second, p.first});
        for (auto &p : e) ve.push_back({p.second, p.first});
        sort(vo.rbegin(), vo.rend());
        sort(ve.rbegin(), ve.rend());
        int kept = 0;
        if (vo[0].second != ve[0].second) {
            kept = vo[0].first + ve[0].first;
        } else {
            if (ve.size() > 1) kept = max(kept, vo[0].first + ve[1].first);
            if (vo.size() > 1) kept = max(kept, vo[1].first + ve[0].first);
            if (ve.size() == 1 && vo.size() == 1) kept = vo[0].first;
        }
        printf("%d\n", n - kept);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
