#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<pair<long long, long long>> pts;

int main() {
    scanf("%d %d", &n, &k);
    pts.resize(n);
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &pts[i].first, &pts[i].second);
        ans = max(ans, pts[i].first * pts[i].second);
    }
    if (k == 1) {
        printf("%lld\n", ans);
        return 0;
    }
    sort(pts.begin(), pts.end(), [](const pair<long long,long long>& a,
                                   const pair<long long,long long>& b) {
        return a.first > b.first;
    });
    ans = 0;
    priority_queue<long long, vector<long long>, greater<long long>> heap;
    for (int i = 0; i < n; i++) {
        heap.push(pts[i].second);
        if ((int)heap.size() > k) heap.pop();
        if ((int)heap.size() == k) {
            ans = max(ans, pts[i].first * heap.top());
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
