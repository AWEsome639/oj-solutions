#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int,int>> w(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &w[i].first, &w[i].second);
    }
    sort(w.begin(), w.end());
    // longest strictly decreasing subsequence of second coordinate
    vector<int> tail;
    for (int i = 0; i < n; ++i) {
        int v = -w[i].second;
        auto it = lower_bound(tail.begin(), tail.end(), v);
        if (it == tail.end()) tail.push_back(v);
        else *it = v;
    }
    printf("%d\n", (int)tail.size());
    return 0;
}
// Time: O(N log N), Memory: O(N)
