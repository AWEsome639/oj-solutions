#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int,int>> a(n);
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &a[i].first, &a[i].second);
    }
    sort(a.begin(), a.end());
    vector<pair<int,int>> res;
    int curL = a[0].first, curR = a[0].second;
    for (int i = 1; i < n; i++) {
        if (a[i].first <= curR) {
            if (a[i].second > curR) curR = a[i].second;
        } else {
            res.push_back({curL, curR});
            curL = a[i].first;
            curR = a[i].second;
        }
    }
    res.push_back({curL, curR});
    for (auto &p : res) {
        printf("%d %d\n", p.first, p.second);
    }
    return 0;
}
