#include <bits/stdc++.h>
using namespace std;
struct Vec { int x, y; };
vector<vector<Vec> > allVecs(301);
vector<vector<Vec> > canonVecs(301);
void initVecs() {
    for (int r = 1; r <= 300; r++) {
        for (int dx = -r; dx <= r; dx++) {
            int rem = r * r - dx * dx;
            int dy = (int)sqrt((double)rem);
            while ((dy + 1) * (dy + 1) <= rem) dy++;
            while (dy * dy > rem) dy--;
            if (dy * dy != rem) continue;
            if (dy == 0) allVecs[r].push_back((Vec){dx, 0});
            else {
                allVecs[r].push_back((Vec){dx, dy});
                allVecs[r].push_back((Vec){dx, -dy});
            }
        }
        for (size_t i = 0; i < allVecs[r].size(); i++) {
            Vec v = allVecs[r][i];
            if (v.x > 0 && v.y >= 0 && v.x >= v.y) canonVecs[r].push_back(v);
        }
    }
}
int n;
int rlen[6];
vector<int> enumIdx;
int fixIdx, detIdx;
Vec chosen[6];
Vec fixVec;
vector<char> presentTab;
long long bestArea2;
int totalLenSum;
vector<int> remSumAfter;
vector<int> detCoordsX, detCoordsY;
bool present(int dx, int dy) {
    if (dx < -300 || dx > 300 || dy < -300 || dy > 300) return false;
    return presentTab[(dx + 300) * 601 + (dy + 300)] != 0;
}
int halfPlane(const Vec& a) {
    return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1;
}
bool angleLess(const Vec& a, const Vec& b) {
    int ha = halfPlane(a), hb = halfPlane(b);
    if (ha != hb) return ha < hb;
    long long cr = (long long)a.x * b.y - (long long)a.y * b.x;
    return cr > 0;
}
void evaluate() {
    Vec vs[6];
    for (int i = 0; i < n; i++) vs[i] = chosen[i];
    // ensure no zero vector
    for (int i = 0; i < n; i++) if (vs[i].x == 0 && vs[i].y == 0) return;
    sort(vs, vs + n, angleLess);
    long long area2 = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            area2 += (long long)vs[i].x * vs[j].y - (long long)vs[i].y * vs[j].x;
    if (area2 < 0) area2 = -area2;
    if (area2 > bestArea2) bestArea2 = area2;
}
void dfs(size_t pos, int sx, int sy) {
    if (pos == enumIdx.size()) {
        int dx = -sx, dy = -sy;
        if (!present(dx, dy)) return;
        chosen[detIdx] = (Vec){dx, dy};
        evaluate();
        return;
    }
    int idx = enumIdx[pos];
    int r = rlen[idx];
    long long remLen = (long long)remSumAfter[pos + 1] + rlen[detIdx];
    long long lim2 = remLen * remLen;
    const vector<Vec>& vs = allVecs[r];
    for (size_t k = 0; k < vs.size(); k++) {
        int nx = sx + vs[k].x, ny = sy + vs[k].y;
        if ((long long)nx * nx + (long long)ny * ny > lim2) continue;
        chosen[idx] = vs[k];
        dfs(pos + 1, nx, ny);
    }
}
int main() {
    initVecs();
    int cnt;
    while (cin >> cnt) {
        if (cnt == 0) break;
        n = cnt;
        for (int i = 0; i < n; i++) cin >> rlen[i];
        // choose fix and det minimizing cost
        long long bestCost = (long long)4e18;
        int bf = 0, bd = 1;
        for (int f = 0; f < n; f++) {
            for (int d = 0; d < n; d++) {
                if (f == d) continue;
                if (canonVecs[rlen[f]].empty()) continue;
                long long cost = (long long)canonVecs[rlen[f]].size();
                bool ok = true;
                for (int i = 0; i < n; i++) {
                    if (i == f || i == d) continue;
                    if (allVecs[rlen[i]].empty()) { ok = false; break; }
                    cost *= (long long)allVecs[rlen[i]].size();
                    if (cost > bestCost) break;
                }
                if (ok && cost < bestCost) { bestCost = cost; bf = f; bd = d; }
            }
        }
        fixIdx = bf; detIdx = bd;
        enumIdx.clear();
        for (int i = 0; i < n; i++) if (i != fixIdx && i != detIdx) enumIdx.push_back(i);
        sort(enumIdx.begin(), enumIdx.end(), [](int a, int b) { return allVecs[rlen[a]].size() < allVecs[rlen[b]].size(); });
        presentTab.assign(601 * 601, 0);
        for (size_t i = 0; i < allVecs[rlen[detIdx]].size(); i++) {
            Vec v = allVecs[rlen[detIdx]][i];
            presentTab[(v.x + 300) * 601 + (v.y + 300)] = 1;
        }
        remSumAfter.assign(enumIdx.size() + 1, 0);
        for (int i = (int)enumIdx.size() - 1; i >= 0; i--) remSumAfter[i] = remSumAfter[i + 1] + rlen[enumIdx[i]];
        bestArea2 = 0;
        for (size_t ci = 0; ci < canonVecs[rlen[fixIdx]].size(); ci++) {
            fixVec = canonVecs[rlen[fixIdx]][ci];
            chosen[fixIdx] = fixVec;
            dfs(0, fixVec.x, fixVec.y);
        }
        if (bestArea2 == 0) cout << -1 << "\n";
        else cout << (bestArea2 / 2) << "\n";
    }
    return 0;
}
