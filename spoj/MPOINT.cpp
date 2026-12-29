#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Pt { int x, y; };
static const int INF = 1000000007;
// Count existing very-visible pairs (A,B) whose rectangle contains P.
// Coordinates transformed by y' = flip ? -y : y. Counts pairs with A in SW', B in NE'.
static ll countDestroyed(const vector<Pt> &pts, size_t pos, int px, int py, bool flip) {
    int pyT = flip ? -py : py;
    vector<Pt> swRev, neMin, nw, se;
    swRev.reserve(pos); neMin.reserve(pts.size() - pos + 1);
    nw.reserve(pos); se.reserve(pts.size() - pos + 1);
    int maxSW = -INF;
    for (int i = (int)pos - 1; i >= 0; i--) {
        int yt = flip ? -pts[i].y : pts[i].y;
        if (yt < pyT) {
            if (yt > maxSW) {
                maxSW = yt;
                swRev.push_back(Pt{pts[i].x, yt});
            }
        } else if (yt > pyT) {
            nw.push_back(Pt{pts[i].x, yt});
        }
    }
    int minNE = INF;
    for (size_t i = pos; i < pts.size(); i++) {
        int yt = flip ? -pts[i].y : pts[i].y;
        if (yt > pyT) {
            if (yt < minNE) {
                minNE = yt;
                neMin.push_back(Pt{pts[i].x, yt});
            }
        } else if (yt < pyT) {
            se.push_back(Pt{pts[i].x, yt});
        }
    }
    reverse(swRev.begin(), swRev.end()); // ascending x, descending y'
    reverse(nw.begin(), nw.end());       // ascending x
    int szNW = (int)nw.size();
    vector<int> sufNW(szNW + 1, INF);
    for (int i = szNW - 1; i >= 0; i--) sufNW[i] = min(sufNW[i + 1], nw[i].y);
    int szB = (int)neMin.size();
    vector<int> seMax(szB, -INF);
    size_t pSE = 0;
    int curMax = -INF;
    for (int j = 0; j < szB; j++) {
        while (pSE < se.size() && se[pSE].x < neMin[j].x) {
            curMax = max(curMax, se[pSE].y);
            pSE++;
        }
        seMax[j] = curMax;
    }
    int j1 = szB;      // smallest j with neMin[j].y <= minY_NW(A)
    int j2 = szB - 1;  // largest j with seMax[j] <= A.y
    int pNW = 0;
    ll res = 0;
    for (size_t i = 0; i < swRev.size(); i++) {
        int ax = swRev[i].x, ay = swRev[i].y;
        while (pNW < szNW && nw[pNW].x < ax) pNW++;
        int minY = sufNW[pNW];
        while (j1 > 0 && neMin[j1 - 1].y <= minY) j1--;
        while (j2 >= 0 && seMax[j2] > ay) j2--;
        if (j2 >= j1) res += (ll)(j2 - j1 + 1);
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> pts;
    pts.reserve(N);
    ll visible = 0;
    for (int step = 0; step < N; step++) {
        int px, py;
        cin >> px >> py;
        // find insertion pos by x
        size_t pos = 0;
        while (pos < pts.size() && pts[pos].x < px) pos++;
        // count new visible pairs with this point
        ll created = 0;
        int minNE = INF, maxSE = -INF;
        for (int i = (int)pos - 1; i >= 0; i--) {
            if (pts[i].y > py) {
                if (pts[i].y < minNE) { minNE = pts[i].y; created++; }
            } else {
                if (pts[i].y > maxSE) { maxSE = pts[i].y; created++; }
            }
        }
        minNE = INF; maxSE = -INF;
        for (size_t i = pos; i < pts.size(); i++) {
            if (pts[i].y > py) {
                if (pts[i].y < minNE) { minNE = pts[i].y; created++; }
            } else {
                if (pts[i].y > maxSE) { maxSE = pts[i].y; created++; }
            }
        }
        ll destroyed = countDestroyed(pts, pos, px, py, false) + countDestroyed(pts, pos, px, py, true);
        visible = visible - destroyed + created;
        pts.insert(pts.begin() + pos, Pt{px, py});
        cout << visible << '\n';
    }
    return 0;
}
