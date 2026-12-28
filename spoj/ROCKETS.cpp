#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; int color; int idx; };
static vector<Pt> pts;
static vector<int> ansR;
static void solveSet(vector<int>& ids) {
    if (ids.empty()) return;
    int p = ids[0];
    for (int id : ids) {
        if (pts[id].x < pts[p].x || (pts[id].x == pts[p].x && pts[id].y < pts[p].y)) p = id;
    }
    long long px = pts[p].x, py = pts[p].y;
    int pc = pts[p].color;
    vector<int> o;
    o.reserve(ids.size() - 1);
    for (int id : ids) if (id != p) o.push_back(id);
    sort(o.begin(), o.end(), [&](int a, int b) {
        long long ax = pts[a].x - px, ay = pts[a].y - py;
        long long bx = pts[b].x - px, by = pts[b].y - py;
        long long cr = ax * by - ay * bx;
        return cr > 0;
    });
    int diff = 0;
    int bestPos = -1, bestScore = INT_MAX;
    int sz = (int)o.size();
    for (int pos = 0; pos < sz; pos++) {
        int c = pts[o[pos]].color;
        if (c != pc && diff == 0) {
            int score = abs(2 * pos - sz);
            if (score < bestScore) { bestScore = score; bestPos = pos; }
        }
        diff += (c == 0 ? 1 : -1);
    }
    int qpos = bestPos;
    if (qpos == -1) qpos = sz - 1; // should not happen
    int q = o[qpos];
    if (pc == 0) ansR[pts[p].idx] = pts[q].idx;
    else ansR[pts[q].idx] = pts[p].idx;
    vector<int> left(o.begin(), o.begin() + qpos);
    vector<int> right(o.begin() + qpos + 1, o.end());
    if (!left.empty()) solveSet(left);
    if (!right.empty()) solveSet(right);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; cin >> n;
        pts.assign(2 * n, {});
        for (int i = 0; i < n; i++) {
            cin >> pts[i].x >> pts[i].y;
            pts[i].color = 0; pts[i].idx = i;
        }
        for (int i = 0; i < n; i++) {
            cin >> pts[n + i].x >> pts[n + i].y;
            pts[n + i].color = 1; pts[n + i].idx = i;
        }
        ansR.assign(n, -1);
        vector<int> all(2 * n);
        iota(all.begin(), all.end(), 0);
        solveSet(all);
        for (int i = 0; i < n; i++) cout << (ansR[i] + 1) << '\n';
    }
    return 0;
}
