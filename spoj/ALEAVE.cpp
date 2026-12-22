#include <bits/stdc++.h>
using namespace std;

int main() {
    int m;
    cin >> m;
    vector<pair<int, int>> intervals(m);
    for (int i = 0; i < m; ++i) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    sort(intervals.begin(), intervals.end());
    int total = 0, cur_start = -1, cur_end = -1;
    for (auto &iv : intervals) {
        int s = iv.first, e = iv.second;
        if (cur_end < 0) {
            cur_start = s;
            cur_end = e;
        } else if (s > cur_end) {
            total += cur_end - cur_start;
            cur_start = s;
            cur_end = e;
        } else {
            cur_end = max(cur_end, e);
        }
    }
    if (cur_end >= 0) total += cur_end - cur_start;
    cout << total << endl;
    return 0;
}