#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (1LL << 62);

struct Point { ll x, y; int idx; };

static ll bestDist;
static int bestA, bestB;
static vector<Point> pts, tmpBuf;

static ll dist2(const Point& a, const Point& b) {
    ll dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}
static void upd(const Point& a, const Point& b) {
    ll d = dist2(a, b);
    if (d < bestDist) {
        bestDist = d;
        bestA = min(a.idx, b.idx);
        bestB = max(a.idx, b.idx);
    }
}

static void solve(int l, int r) {
    if (r - l <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++)
                upd(pts[i], pts[j]);
        sort(pts.begin() + l, pts.begin() + r, [](const Point& a, const Point& b) {
            return a.y != b.y ? a.y < b.y : a.x < b.x;
        });
        return;
    }
    int mid = (l + r) >> 1;
    ll midX = pts[mid].x;
    solve(l, mid);
    solve(mid, r);
    // merge by y
    int i = l, j = mid, k = l;
    while (i < mid && j < r) {
        if (pts[i].y <= pts[j].y) tmpBuf[k++] = pts[i++];
        else tmpBuf[k++] = pts[j++];
    }
    while (i < mid) tmpBuf[k++] = pts[i++];
    while (j < r) tmpBuf[k++] = pts[j++];
    for (int t = l; t < r; t++) pts[t] = tmpBuf[t];
    vector<int> strip;
    for (int t = l; t < r; t++) {
        ll dx = pts[t].x - midX;
        if (dx * dx < bestDist) strip.push_back(t);
    }
    for (size_t a = 0; a < strip.size(); a++) {
        for (size_t b = a + 1; b < strip.size(); b++) {
            ll dy = pts[strip[b]].y - pts[strip[a]].y;
            if (dy * dy >= bestDist) break;
            upd(pts[strip[a]], pts[strip[b]]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    pts.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].idx = i;
    }
    tmpBuf.resize(n);
    sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    bestDist = INF;
    solve(0, n);
    printf("%d %d %.6f\n", bestA, bestB, sqrt((double)bestDist));
    return 0;
}
