#include <bits/stdc++.h>
using namespace std;

// Construct a closed polyline that visits every directed segment.
// Trivial valid tour: for each segment, move to its start, traverse it to
// its end, then close back to the first start. Consecutive duplicate points
// are removed.

struct Pt { long long x, y; };

int main() {
    int n;
    scanf("%d", &n);
    vector<Pt> s(n), t(n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld %lld", &s[i].x, &s[i].y, &t[i].x, &t[i].y);
    }

    vector<Pt> pts;
    pts.push_back(s[0]);
    for (int i = 0; i < n; i++) {
        pts.push_back(s[i]);
        pts.push_back(t[i]);
    }
    pts.push_back(s[0]);

    vector<Pt> cleaned;
    for (const Pt &p : pts) {
        if (cleaned.empty() || cleaned.back().x != p.x || cleaned.back().y != p.y) {
            cleaned.push_back(p);
        }
    }
    // ensure closed
    if (cleaned.front().x != cleaned.back().x || cleaned.front().y != cleaned.back().y) {
        cleaned.push_back(cleaned.front());
    }

    printf("%d\n", (int)cleaned.size());
    for (const Pt &p : cleaned) {
        printf("%lld %lld\n", p.x, p.y);
    }
    return 0;
}

// Time: O(n), Memory: O(n)
