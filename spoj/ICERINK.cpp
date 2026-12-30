#include <bits/stdc++.h>
using namespace std;

struct VSeg {
    int x, y1, y2;
};
struct HSeg {
    int y, x1, x2;
};

static inline bool bitAt(const vector<uint64_t>& a, size_t i) {
    return (a[i >> 6] >> (i & 63)) & 1ULL;
}

static inline void setBit(vector<uint64_t>& a, size_t i) {
    a[i >> 6] |= 1ULL << (i & 63);
}

static void fillBits(vector<uint64_t>& a, size_t l, size_t r, bool value) {
    if (l >= r) return;
    size_t wl = l >> 6, wr = (r - 1) >> 6;
    uint64_t ml = ~0ULL << (l & 63);
    uint64_t mr = (r & 63) ? ((1ULL << (r & 63)) - 1) : ~0ULL;
    if (wl == wr) {
        uint64_t m = ml & mr;
        if (value) a[wl] |= m;
        else a[wl] &= ~m;
        return;
    }
    if (value) a[wl] |= ml;
    else a[wl] &= ~ml;
    for (size_t w = wl + 1; w < wr; ++w) a[w] = value ? ~0ULL : 0ULL;
    if (value) a[wr] |= mr;
    else a[wr] &= ~mr;
}

static const size_t NOPOS = numeric_limits<size_t>::max();

static inline uint64_t lowBits(unsigned n) {
    return n == 64 ? ~0ULL : ((1ULL << n) - 1);
}

// Two-level index for predecessor/successor queries on one compressed
// row/column.  A row has at most 5002 bits, hence at most two summary words.
struct BitIndex {
    vector<uint64_t> summary;
    BitIndex() {}
    explicit BitIndex(const vector<uint64_t>& a) {
        summary.assign((a.size() + 63) / 64, 0);
        for (size_t w = 0; w < a.size(); ++w)
            if (a[w]) summary[w >> 6] |= 1ULL << (w & 63);
    }
    size_t next(const vector<uint64_t>& a, size_t l, size_t r) const {
        if (l >= r) return NOPOS;
        size_t first = l >> 6, last = (r - 1) >> 6;
        uint64_t x = a[first] & (~0ULL << (l & 63));
        if (first == last) {
            x &= lowBits((r & 63) ? (r & 63) : 64);
            return x ? first * 64 + __builtin_ctzll(x) : NOPOS;
        }
        if (x) return first * 64 + __builtin_ctzll(x);
        size_t w = first + 1;
        while (w <= last) {
            size_t sw = w >> 6;
            uint64_t m = summary[sw] & (~0ULL << (w & 63));
            if (sw == (last >> 6)) m &= lowBits((last & 63) + 1);
            if (!m) {
                if (sw == (last >> 6)) break;
                w = (sw + 1) << 6;
                continue;
            }
            size_t cand = (sw << 6) + __builtin_ctzll(m);
            uint64_t val = a[cand];
            if (cand == last) val &= lowBits((r & 63) ? (r & 63) : 64);
            if (val) return cand * 64 + __builtin_ctzll(val);
            w = cand + 1;
        }
        return NOPOS;
    }
    size_t prev(const vector<uint64_t>& a, size_t l, size_t r) const {
        if (l >= r) return NOPOS;
        size_t first = l >> 6, last = (r - 1) >> 6;
        uint64_t x = a[last] & lowBits((r & 63) ? (r & 63) : 64);
        if (first == last) {
            x &= ~0ULL << (l & 63);
            return x ? last * 64 + 63 - __builtin_clzll(x) : NOPOS;
        }
        if (x) return last * 64 + 63 - __builtin_clzll(x);
        size_t w = last - 1;
        for (;;) {
            size_t sw = w >> 6;
            uint64_t m = summary[sw] & lowBits((w & 63) + 1);
            if (sw == first) m &= ~0ULL << (l & 63);
            if (!m) {
                if (sw == first) break;
                w = (sw << 6) - 1;
                continue;
            }
            size_t cand = (sw << 6) + 63 - __builtin_clzll(m);
            uint64_t val = a[cand];
            if (cand == first) val &= ~0ULL << (l & 63);
            if (val) return cand * 64 + 63 - __builtin_clzll(val);
            if (cand == first) break;
            w = cand - 1;
        }
        return NOPOS;
    }
};

struct Rink {
    int sx, sy, fx, fy;
    vector<VSeg> v;
    vector<HSeg> h;
};

static int solveOne(const Rink& in) {
    vector<int> X, Y;
    X.reserve(in.v.size() + 2);
    Y.reserve(in.h.size() + 2);
    X.push_back(in.sx); X.push_back(in.fx);
    Y.push_back(in.sy); Y.push_back(in.fy);
    for (const auto& e : in.v) X.push_back(e.x);
    for (const auto& e : in.h) Y.push_back(e.y);
    sort(X.begin(), X.end()); X.erase(unique(X.begin(), X.end()), X.end());
    sort(Y.begin(), Y.end()); Y.erase(unique(Y.begin(), Y.end()), Y.end());
    const int nx = (int)X.size(), ny = (int)Y.size();

    vector<VSeg> v = in.v;
    vector<HSeg> h = in.h;
    for (auto& e : v) {
        e.x = lower_bound(X.begin(), X.end(), e.x) - X.begin();
        e.y1 = lower_bound(Y.begin(), Y.end(), e.y1) - Y.begin();
        e.y2 = lower_bound(Y.begin(), Y.end(), e.y2) - Y.begin();
    }
    for (auto& e : h) {
        e.y = lower_bound(Y.begin(), Y.end(), e.y) - Y.begin();
        e.x1 = lower_bound(X.begin(), X.end(), e.x1) - X.begin();
        e.x2 = lower_bound(X.begin(), X.end(), e.x2) - X.begin();
    }
    const int si = lower_bound(X.begin(), X.end(), in.sx) - X.begin();
    const int sj = lower_bound(Y.begin(), Y.end(), in.sy) - Y.begin();
    const int fi = lower_bound(X.begin(), X.end(), in.fx) - X.begin();
    const int fj = lower_bound(Y.begin(), Y.end(), in.fy) - Y.begin();

    // hInside(j,i): the open horizontal elementary interval
    // (X[i],X[i+1]) x {Y[j]} is strictly inside an obstacle.
    // vInside is analogous.  Boundary intervals are explicitly cleared,
    // since sliding along a wall is legal.
    vector<uint64_t> hInside(((size_t)(nx - 1) * ny + 63) / 64, 0);
    vector<uint64_t> vInside(((size_t)nx * (ny - 1) + 63) / 64, 0);
    vector<uint64_t> hBoundary(((size_t)(nx - 1) * ny + 63) / 64, 0);
    vector<uint64_t> vBoundary(((size_t)nx * (ny - 1) + 63) / 64, 0);
    vector<vector<int>> addY(ny), remY(ny), addX(nx), remX(nx);
    vector<vector<pair<int,int>>> hAt(ny), vAt(nx);
    for (int k = 0; k < (int)v.size(); ++k) {
        addY[v[k].y1].push_back(k);
        remY[v[k].y2].push_back(k);
        vAt[v[k].x].push_back({v[k].y1, v[k].y2});
    }
    for (int k = 0; k < (int)h.size(); ++k) {
        addX[h[k].x1].push_back(k);
        remX[h[k].x2].push_back(k);
        hAt[h[k].y].push_back({h[k].x1, h[k].x2});
    }

    set<int> active;
    for (int j = 0; j < ny; ++j) {
        for (int k : remY[j]) active.erase(v[k].x);
        for (int k : addY[j]) active.insert(v[k].x);
        auto it = active.begin();
        while (it != active.end()) {
            int l = *it++;
            if (it == active.end()) break; // Valid polygons always pair up.
            int r = *it++;
            fillBits(hInside, (size_t)j * (nx - 1) + l,
                     (size_t)j * (nx - 1) + r, true);
        }
        for (auto p : hAt[j])
            fillBits(hInside, (size_t)j * (nx - 1) + p.first,
                     (size_t)j * (nx - 1) + p.second, false);
        for (auto p : hAt[j])
            fillBits(hBoundary, (size_t)j * (nx - 1) + p.first,
                     (size_t)j * (nx - 1) + p.second, true);
    }

    active.clear();
    for (int i = 0; i < nx; ++i) {
        for (int k : remX[i]) active.erase(h[k].y);
        for (int k : addX[i]) active.insert(h[k].y);
        auto it = active.begin();
        while (it != active.end()) {
            int l = *it++;
            if (it == active.end()) break;
            int r = *it++;
            fillBits(vInside, (size_t)i * (ny - 1) + l,
                     (size_t)i * (ny - 1) + r, true);
        }
        for (auto p : vAt[i])
            fillBits(vInside, (size_t)i * (ny - 1) + p.first,
                     (size_t)i * (ny - 1) + p.second, false);
        for (auto p : vAt[i])
            fillBits(vBoundary, (size_t)i * (ny - 1) + p.first,
                     (size_t)i * (ny - 1) + p.second, true);
    }

    // Relative-interior walls block in both directions.  At an endpoint,
    // only BOUND -> OUT (peeling off a convex corner) is not a collision.
    sort(v.begin(), v.end(), [](const VSeg& a, const VSeg& b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.y1 != b.y1) return a.y1 < b.y1;
        return a.y2 < b.y2;
    });
    vector<uint32_t> rowOff(ny + 1, 0);
    for (const auto& e : v)
        for (int j = e.y1 + 1; j < e.y2; ++j) ++rowOff[j + 1];
    for (int j = 0; j < ny; ++j) rowOff[j + 1] += rowOff[j];
    vector<uint32_t> rowPos(rowOff.begin(), rowOff.end() - 1);
    vector<uint16_t> rowWall(rowOff.back());
    for (const auto& e : v)
        for (int j = e.y1 + 1; j < e.y2; ++j) rowWall[rowPos[j]++] = (uint16_t)e.x;
    vector<vector<uint16_t>> rowEndLeft(ny), rowEndRight(ny);
    for (const auto& e : v) {
        for (int z = 0; z < 2; ++z) {
            int j = z ? e.y2 : e.y1, k = e.x;
            size_t base = (size_t)j * (nx - 1);
            bool li = k > 0 && bitAt(hInside, base + k - 1);
            bool ri = k + 1 < nx && bitAt(hInside, base + k);
            bool lb = k > 0 && bitAt(hBoundary, base + k - 1);
            bool rb = k + 1 < nx && bitAt(hBoundary, base + k);
            if (!(rb && !li)) rowEndLeft[j].push_back((uint16_t)k);
            if (!(lb && !ri)) rowEndRight[j].push_back((uint16_t)k);
        }
    }

    sort(h.begin(), h.end(), [](const HSeg& a, const HSeg& b) {
        if (a.y != b.y) return a.y < b.y;
        if (a.x1 != b.x1) return a.x1 < b.x1;
        return a.x2 < b.x2;
    });
    vector<uint32_t> colOff(nx + 1, 0);
    for (const auto& e : h)
        for (int i = e.x1 + 1; i < e.x2; ++i) ++colOff[i + 1];
    for (int i = 0; i < nx; ++i) colOff[i + 1] += colOff[i];
    vector<uint32_t> colPos(colOff.begin(), colOff.end() - 1);
    vector<uint16_t> colWall(colOff.back());
    for (const auto& e : h)
        for (int i = e.x1 + 1; i < e.x2; ++i) colWall[colPos[i]++] = (uint16_t)e.y;
    vector<vector<uint16_t>> colEndDown(nx), colEndUp(nx);
    for (const auto& e : h) {
        for (int z = 0; z < 2; ++z) {
            int i = z ? e.x2 : e.x1, k = e.y;
            size_t base = (size_t)i * (ny - 1);
            bool di = k > 0 && bitAt(vInside, base + k - 1);
            bool ui = k + 1 < ny && bitAt(vInside, base + k);
            bool db = k > 0 && bitAt(vBoundary, base + k - 1);
            bool ub = k + 1 < ny && bitAt(vBoundary, base + k);
            if (!(ub && !di)) colEndDown[i].push_back((uint16_t)k);
            if (!(db && !ui)) colEndUp[i].push_back((uint16_t)k);
        }
    }

    const size_t states = (size_t)nx * ny;
    vector<uint64_t> seen((states + 63) / 64, 0);
    vector<uint32_t> q;
    q.reserve(states);
    uint32_t start = (uint32_t)((size_t)si * ny + sj);
    q.push_back(start);
    setBit(seen, start);

    auto tryDirection = [&](int i, int j, int dir, int dist) -> int {
        // dir: 0 left, 1 right, 2 down, 3 up.
        int target = -1;
        if (dir == 0 || dir == 1) {
            const uint16_t* b = rowWall.data() + rowOff[j];
            const uint16_t* e = rowWall.data() + rowOff[j + 1];
            const vector<uint16_t>& ends = dir == 0 ? rowEndLeft[j] : rowEndRight[j];
            if (dir == 0) {
                const uint16_t* it = lower_bound(b, e, (uint16_t)i);
                if (it != b) target = *--it;
                auto jt = lower_bound(ends.begin(), ends.end(), (uint16_t)i);
                if (jt != ends.begin()) {
                    int cand = *--jt;
                    if (target < 0 || cand > target) target = cand;
                }
            } else {
                const uint16_t* it = upper_bound(b, e, (uint16_t)i);
                if (it != e) target = *it;
                auto jt = upper_bound(ends.begin(), ends.end(), (uint16_t)i);
                if (jt != ends.end()) {
                    int cand = *jt;
                    if (target < 0 || cand < target) target = cand;
                }
            }
        } else {
            const uint16_t* b = colWall.data() + colOff[i];
            const uint16_t* e = colWall.data() + colOff[i + 1];
            const vector<uint16_t>& ends = dir == 2 ? colEndDown[i] : colEndUp[i];
            if (dir == 2) {
                const uint16_t* it = lower_bound(b, e, (uint16_t)j);
                if (it != b) target = *--it;
                auto jt = lower_bound(ends.begin(), ends.end(), (uint16_t)j);
                if (jt != ends.begin()) {
                    int cand = *--jt;
                    if (target < 0 || cand > target) target = cand;
                }
            } else {
                const uint16_t* it = upper_bound(b, e, (uint16_t)j);
                if (it != e) target = *it;
                auto jt = upper_bound(ends.begin(), ends.end(), (uint16_t)j);
                if (jt != ends.end()) {
                    int cand = *jt;
                    if (target < 0 || cand < target) target = cand;
                }
            }
        }

        bool finishHere = false;
        if ((dir == 0 || dir == 1) && j == fj) {
            if (dir == 0 && fi < i && (target < 0 || fi >= target)) finishHere = true;
            if (dir == 1 && fi > i && (target < 0 || fi <= target)) finishHere = true;
        }
        if ((dir == 2 || dir == 3) && i == fi) {
            if (dir == 2 && fj < j && (target < 0 || fj >= target)) finishHere = true;
            if (dir == 3 && fj > j && (target < 0 || fj <= target)) finishHere = true;
        }
        if (target < 0 && !finishHere) return -1;

        // Ignoring the wall at t=0 must not allow sliding into a solid.
        bool inside;
        if (dir == 0) inside = bitAt(hInside, (size_t)j * (nx - 1) + i - 1);
        else if (dir == 1) inside = bitAt(hInside, (size_t)j * (nx - 1) + i);
        else if (dir == 2) inside = bitAt(vInside, (size_t)i * (ny - 1) + j - 1);
        else inside = bitAt(vInside, (size_t)i * (ny - 1) + j);
        if (inside) return -1;

        if (finishHere) return dist + 1;
        int ni = (dir == 0 || dir == 1) ? target : i;
        int nj = (dir == 2 || dir == 3) ? target : j;
        uint32_t id = (uint32_t)((size_t)ni * ny + nj);
        if (!bitAt(seen, id)) {
            setBit(seen, id);
            q.push_back(id);
        }
        return -1;
    };

    size_t head = 0;
    for (int dist = 0; head < q.size(); ++dist) {
        size_t layerEnd = q.size();
        while (head < layerEnd) {
            uint32_t id = q[head++];
            int i = id / ny, j = id % ny;
            for (int dir = 0; dir < 4; ++dir) {
                int ans = tryDirection(i, j, dir, dist);
                if (ans >= 0) return ans;
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        Rink in;
        int s;
        cin >> in.sx >> in.sy >> in.fx >> in.fy >> s;
        for (int k = 0; k < s; ++k) {
            int r;
            cin >> r;
            vector<pair<int,int>> p(r);
            for (auto& z : p) cin >> z.first >> z.second;
            for (int i = 0; i < r; ++i) {
                auto a = p[i], b = p[(i + 1) % r];
                if (a.first == b.first) {
                    if (a.second == b.second) continue;
                    in.v.push_back({a.first, min(a.second, b.second), max(a.second, b.second)});
                } else {
                    if (a.first == b.first) continue;
                    in.h.push_back({a.second, min(a.first, b.first), max(a.first, b.first)});
                }
            }
        }
        int ans = solveOne(in);
        if (ans < 0) cout << "NO\n";
        else cout << ans << '\n';
    }
    return 0;
}
