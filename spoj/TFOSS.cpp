#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

long long cross(const Point& O, const Point& A, const Point& B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

long long dist2(const Point& A, const Point& B) {
    long long dx = A.x - B.x;
    long long dy = A.y - B.y;
    return dx * dx + dy * dy;
}

vector<Point> convex_hull(vector<Point> P) {
    int n = P.size();
    if (n <= 1) return P;
    sort(P.begin(), P.end());
    P.erase(unique(P.begin(), P.end()), P.end());
    n = P.size();
    if (n <= 2) return P;

    vector<Point> lower, upper;
    for (int i = 0; i < n; ++i) {
        while (lower.size() >= 2 && cross(lower[lower.size()-2], lower.back(), P[i]) <= 0)
            lower.pop_back();
        lower.push_back(P[i]);
    }
    for (int i = n-1; i >= 0; --i) {
        while (upper.size() >= 2 && cross(upper[upper.size()-2], upper.back(), P[i]) <= 0)
            upper.pop_back();
        upper.push_back(P[i]);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

long long rotating_calipers(const vector<Point>& hull) {
    int h = hull.size();
    if (h == 1) return 0;
    if (h == 2) return dist2(hull[0], hull[1]);

    long long ans = 0;
    int j = 1;
    for (int i = 0; i < h; ++i) {
        int ni = (i + 1) % h;
        while (true) {
            int nj = (j + 1) % h;
            long long cur = cross(hull[i], hull[ni], hull[j]);
            long long nxt = cross(hull[i], hull[ni], hull[nj]);
            if (llabs(nxt) > llabs(cur)) {
                j = nj;
            } else {
                break;
            }
        }
        ans = max(ans, dist2(hull[i], hull[j]));
        ans = max(ans, dist2(hull[ni], hull[j]));
        int nj = (j + 1) % h;
        ans = max(ans, dist2(hull[i], hull[nj]));
        ans = max(ans, dist2(hull[ni], hull[nj]));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<Point> pts(n);
        for (int i = 0; i < n; ++i) {
            cin >> pts[i].x >> pts[i].y;
        }
        vector<Point> hull = convex_hull(pts);
        long long ans = rotating_calipers(hull);
        cout << ans << "\n";
    }
    return 0;
}
