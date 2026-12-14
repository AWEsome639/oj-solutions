#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Pile { ll w, wear; };

int main() {
    int t; scanf("%d", &t);
    while (t--) {
        int n; scanf("%d", &n);
        priority_queue<Pile, vector<Pile>, bool(*)(const Pile&, const Pile&)> pq(
            [](const Pile &a, const Pile &b) { return a.w > b.w; });
        for (int i = 0; i < n; ++i) { ll w; scanf("%lld", &w); pq.push({w, 0}); }
        ll ans = 0;
        while (pq.size() > 1) {
            Pile a = pq.top(); pq.pop();
            Pile b = pq.top(); pq.pop();
            // lift the lighter pile on top
            if (a.w > b.w) swap(a, b);
            ans += a.w + a.wear + b.wear;
            ll wear = 2 * max(a.wear, b.wear) + 1;
            pq.push({a.w + b.w, wear});
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
