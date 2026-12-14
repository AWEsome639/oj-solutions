#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
    P operator-(const P &o) const { return {x - o.x, y - o.y}; }
    P operator+(const P &o) const { return {x + o.x, y + o.y}; }
    bool operator<(const P &o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const P &o) const { return x == o.x && y == o.y; }
};

long long cross(P a, P b) { return a.x * b.y - a.y * b.x; }

vector<P> convexHull(vector<P> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int m = (int)pts.size();
    if (m <= 2) return pts;
    vector<P> h(2 * m);
    int k = 0;
    for (int i = 0; i < m; i++) {
        while (k >= 2 && cross(h[k-1]-h[k-2], pts[i]-h[k-2]) <= 0) k--;
        h[k++] = pts[i];
    }
    int lower = k + 1;
    for (int i = m - 2; i >= 0; i--) {
        while (k >= lower && cross(h[k-1]-h[k-2], pts[i]-h[k-2]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return h;
}

void rotateLowest(vector<P> &h) {
    int idx = 0;
    for (int i = 1; i < (int)h.size(); i++)
        if (h[i].y < h[idx].y || (h[i].y == h[idx].y && h[i].x < h[idx].x)) idx = i;
    rotate(h.begin(), h.begin() + idx, h.end());
}

vector<P> minkowski(vector<P> A, vector<P> B) {
    if (A.empty()) return B;
    if (B.empty()) return A;
    rotateLowest(A); rotateLowest(B);
    int na = (int)A.size(), nb = (int)B.size();
    vector<P> ea(na), eb(nb);
    for (int i = 0; i < na; i++) ea[i] = A[(i+1)%na] - A[i];
    for (int i = 0; i < nb; i++) eb[i] = B[(i+1)%nb] - B[i];
    vector<P> res;
    P cur = A[0] + B[0];
    res.push_back(cur);
    int i = 0, j = 0;
    while (i < na || j < nb) {
        if (i == na) { cur = cur + eb[j]; j++; }
        else if (j == nb) { cur = cur + ea[i]; i++; }
        else {
            long long c = cross(ea[i], eb[j]);
            if (c >= 0) { cur = cur + ea[i]; i++; }
            else { cur = cur + eb[j]; j++; }
        }
        res.push_back(cur);
    }
    res.pop_back();
    return res;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<P> hull = {{0, 0}};
    for (int g = 0; g < N; g++) {
        int G; cin >> G;
        vector<P> pts(G);
        for (int i = 0; i < G; i++) cin >> pts[i].x >> pts[i].y;
        vector<P> h = convexHull(pts);
        hull = minkowski(hull, h);
    }
    long long ans = 0;
    for (P p : hull) ans = max(ans, p.x * p.x + p.y * p.y);
    cout << ans << "\n";
    return 0;
}
// Time: O(total V log V + total hull size), Memory: O(total V)
