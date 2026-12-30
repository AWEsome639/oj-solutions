#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#ifdef OFBEAT_DEBUG
#include <cassert>
#endif

/*
  SPOJ OFBEAT - Officers on the Beat

  Streets = maximal connected components of (closed polygon) intersected with
  integer grid lines.  Select the minimum number of streets such that every
  street intersects a selected street (a total dominating set of the street
  intersection graph).  Horizontal and vertical selections decompose:
      answer = min #vertical streets covering all horizontal streets
             + min #horizontal streets covering all vertical streets.

  Minimum cover of horizontal grid segments by vertical grid segments in a
  simple (polygon-bounded) grid is solved by the leaf-contraction algorithm
  (Kosowski-Malafiejski-Zylinski, MinMGG; Zylinski's thesis, Thm 6.36/6.38):
  put S = all horizontal streets.  Two segments of S are neighbours if they
  are consecutive along some vertical street.  Repeatedly take a segment g
  with a unique neighbour h, and replace g,h by the orthogonal projection of
  g onto h (the span of columns where g and h intersect the same vertical
  street, placed on h's row).  When no leaf remains, every remaining segment
  needs its own vertical street, and that count is the optimum.

  Geometry is compressed to O(n) column and row representatives; the dynamic
  leaf contraction runs in near-linear time in the occupied cells of the
  compressed grid.
*/

struct HEdge { ll y, xl, xr; };
struct VEdge { ll x, yl, yr; };

struct HRunInit { int row, l, r; };
struct VRunInit { int col, b, t; };

// ---------------------------------------------------------------- pair map
struct PairMap {
    vector<uint64_t> keys;
    vector<int> vals;
    size_t mask = 0, sz = 0;

    static inline uint64_t hs(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    void init(size_t expected) {
        size_t cap = 16;
        while (cap < expected * 2 + 16) cap <<= 1;
        keys.assign(cap, 0);
        vals.assign(cap, 0);
        mask = cap - 1;
        sz = 0;
    }
    void grow() {
        vector<uint64_t> ok = move(keys);
        vector<int> ov = move(vals);
        size_t ncap = ok.size() << 1;
        if (ncap < 16) ncap = 16;
        keys.assign(ncap, 0);
        vals.assign(ncap, 0);
        mask = ncap - 1;
        size_t cnt = 0;
        for (size_t i = 0; i < ok.size(); i++) {
            if (ok[i] == 0) continue;
            size_t p = hs(ok[i]) & mask;
            while (keys[p]) p = (p + 1) & mask;
            keys[p] = ok[i];
            vals[p] = ov[i];
            cnt++;
        }
        sz = cnt;
    }
    inline size_t locate(uint64_t key) const {
        size_t p = hs(key) & mask;
        while (keys[p] && keys[p] != key) p = (p + 1) & mask;
        return p;
    }
    void eraseAt(size_t hole) {
        size_t nxt = (hole + 1) & mask;
        while (keys[nxt] != 0) {
            size_t home = hs(keys[nxt]) & mask;
            if (((hole - home) & mask) < ((nxt - home) & mask)) {
                keys[hole] = keys[nxt];
                vals[hole] = vals[nxt];
                hole = nxt;
            }
            nxt = (nxt + 1) & mask;
        }
        keys[hole] = 0;
        vals[hole] = 0;
    }
    inline int inc(uint64_t key) {
        if ((sz + 1) * 10 > keys.size() * 7) grow();
        size_t p = locate(key);
        if (keys[p] == key) return vals[p]++;
        keys[p] = key;
        vals[p] = 1;
        sz++;
        return 0;
    }
    inline int dec(uint64_t key) {
        size_t p = locate(key);
        int nv = --vals[p];
        if (nv == 0) {
            eraseAt(p);
            sz--;
        }
        return nv;
    }
};

// ------------------------------------------------------------ cover solver
struct CoverSolver {
    struct Seg {
        int row, l, r;
        int deg, xorNb;
        unsigned char active;
    };
    int W = 0, H = 0;
    vector<Seg> segs;
    vector<int> segAt, prevAt, nextAt;
    PairMap pm;
    vector<int> stk;
    int activeCount = 0;

    inline uint64_t pairKey(int u, int v) const {
        int a = min(u, v), b = max(u, v);
        return (uint64_t)(uint32_t)a << 32 | (uint32_t)b;
    }
    inline void addPair(int u, int v) {
        if (u == v) return;
        uint64_t key = pairKey(u, v);
        int old = pm.inc(key);
        if (old == 0) {
            if (++segs[u].deg == 1 && segs[u].active) stk.push_back(u);
            segs[u].xorNb ^= v;
            if (++segs[v].deg == 1 && segs[v].active) stk.push_back(v);
            segs[v].xorNb ^= u;
        }
    }
    inline void removePair(int u, int v) {
        if (u == v) return;
        uint64_t key = pairKey(u, v);
        int nv = pm.dec(key);
        if (nv == 0) {
            --segs[u].deg;
            segs[u].xorNb ^= v;
            if (segs[u].deg == 1 && segs[u].active) stk.push_back(u);
            --segs[v].deg;
            segs[v].xorNb ^= u;
            if (segs[v].deg == 1 && segs[v].active) stk.push_back(v);
        }
    }

    int solve(int W_, int H_, const vector<HRunInit>& hrs, const vector<VRunInit>& vrs) {
        W = W_;
        H = H_;
        long long cells = 1LL * W * H;
        segAt.assign((size_t)cells, -1);
        prevAt.assign((size_t)cells, -1);
        nextAt.assign((size_t)cells, -1);
        segs.clear();
        segs.reserve(hrs.size() * 2 + 16);
        stk.clear();
        stk.reserve(hrs.size() * 2 + 16);
        activeCount = (int)hrs.size();
        pm.init(hrs.size() * 2 + 16);

        [[maybe_unused]] long long totalHCells = 0;
        for (const auto& h : hrs) {
            int id = (int)segs.size();
            segs.push_back({h.row, h.l, h.r, 0, 0, 1});
            for (int c = h.l; c <= h.r; c++) {
                int node = c * H + h.row;
#ifdef OFBEAT_DEBUG
                assert(segAt[node] == -1);
#endif
                segAt[node] = id;
            }
            totalHCells += h.r - h.l + 1;
        }
        // link nodes along each vertical street and build initial neighbour pairs
        [[maybe_unused]] long long linked = 0;
        for (const auto& v : vrs) {
            int prev = -1, prevSeg = -1;
            int colBase = v.col * H;
            for (int j = v.b; j <= v.t; j++) {
                int node = colBase + j;
                int sid = segAt[node];
#ifdef OFBEAT_DEBUG
                assert(sid != -1);
#endif
                linked++;
                prevAt[node] = prev;
                if (prev != -1) {
                    nextAt[prev] = node;
                    if (prevSeg != sid) addPair(prevSeg, sid);
                }
                prev = node;
                prevSeg = sid;
            }
        }
#ifdef OFBEAT_DEBUG
        assert(linked == totalHCells);
#endif
        while (!stk.empty()) {
            int g = stk.back();
            stk.pop_back();
            if (!segs[g].active || segs[g].deg != 1) continue;
            int h = segs[g].xorNb;
            if (h < 0 || h >= (int)segs.size() || !segs[h].active || h == g) continue;

            int gRow = segs[g].row, gl = segs[g].l, gr = segs[g].r;
            int hRow = segs[h].row, hl = segs[h].l, hr = segs[h].r;

            // projection of g onto h: span of columns where g's node is adjacent to h's node
            int L = INT_MAX, R = -1;
            [[maybe_unused]] int commonCnt = 0;
            for (int c = gl; c <= gr; c++) {
                int x = c * H + gRow;
                int p = prevAt[x], n = nextAt[x];
#ifdef OFBEAT_DEBUG
                if (p != -1) assert(segAt[p] == h);
                if (n != -1) assert(segAt[n] == h);
#endif
                if (p != -1 || n != -1) {
                    commonCnt++;
                    if (c < L) L = c;
                    if (c > R) R = c;
                }
            }
            if (L > R) continue; // should not happen when deg == 1
#ifdef OFBEAT_DEBUG
            assert(commonCnt == R - L + 1);
            assert(R <= hr && L >= hl);
#endif

            segs[g].active = 0;
            segs[h].active = 0;
            int i = (int)segs.size();
            segs.push_back({hRow, L, R, 0, 0, 1});
            activeCount--;

            // remove g's nodes
            for (int c = gl; c <= gr; c++) {
                int x = c * H + gRow;
                int p = prevAt[x], n = nextAt[x];
                if (p != -1) removePair(g, segAt[p]);
                if (n != -1) removePair(g, segAt[n]);
                if (p != -1 && n != -1) {
                    int sp = segAt[p], sn = segAt[n];
                    if (sp != sn) addPair(sp, sn);
                }
                if (p != -1) nextAt[p] = n;
                if (n != -1) prevAt[n] = p;
                segAt[x] = -1;
                prevAt[x] = -1;
                nextAt[x] = -1;
            }
            // replace h by i on [L,R], remove h elsewhere
            for (int c = hl; c <= hr; c++) {
                int x = c * H + hRow;
#ifdef OFBEAT_DEBUG
                assert(segAt[x] == h);
#endif
                int p = prevAt[x], n = nextAt[x];
                if (c >= L && c <= R) {
                    if (p != -1) {
                        int sp = segAt[p];
                        removePair(h, sp);
                        addPair(i, sp);
                    }
                    if (n != -1) {
                        int sn = segAt[n];
                        removePair(h, sn);
                        addPair(i, sn);
                    }
                    segAt[x] = i;
                } else {
                    if (p != -1) removePair(h, segAt[p]);
                    if (n != -1) removePair(h, segAt[n]);
                    if (p != -1 && n != -1) {
                        int sp = segAt[p], sn = segAt[n];
                        if (sp != sn) addPair(sp, sn);
                    }
                    if (p != -1) nextAt[p] = n;
                    if (n != -1) prevAt[n] = p;
                    segAt[x] = -1;
                    prevAt[x] = -1;
                    nextAt[x] = -1;
                }
            }
        }
        return activeCount;
    }
};

// ------------------------------------------------------------------ solver
struct Solver {
    int n = 0;
    vector<ll> a;
    vector<pair<ll,ll>> pts;
    vector<HEdge> hedges;
    vector<VEdge> vedges;
    vector<ll> xs, ys;
    vector<ll> cx2, ry2;
    vector<int> colKind, colIdx, rowKind, rowIdx;
    vector<int> colBoundaryRep, colSlabRep, rowBoundaryRep, rowSlabRep;
    int mx = 0, my = 0, C = 0, R = 0;
    vector<unsigned char> inside; // [xSlab * yBands + yBand]
    int xSlabs = 0, yBands = 0;
    vector<HRunInit> hruns;
    vector<VRunInit> vruns;

    inline unsigned char& cell(int xslab, int yband) {
        return inside[(size_t)xslab * yBands + yband];
    }
    inline unsigned char cellVal(int xslab, int yband) const {
        return inside[(size_t)xslab * yBands + yband];
    }
    inline int yIndexOf(ll y) const {
        return (int)(lower_bound(ys.begin(), ys.end(), y) - ys.begin());
    }
    inline int xIndexOf(ll x) const {
        return (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
    }
    inline pair<int,int> rowRange(ll ya, ll yb) const {
        int lo = (int)(lower_bound(ry2.begin(), ry2.end(), 2 * ya) - ry2.begin());
        int hi = (int)(upper_bound(ry2.begin(), ry2.end(), 2 * yb) - ry2.begin()) - 1;
        return {lo, hi};
    }
    inline pair<int,int> colRange(ll xa, ll xb) const {
        int lo = (int)(lower_bound(cx2.begin(), cx2.end(), 2 * xa) - cx2.begin());
        int hi = (int)(upper_bound(cx2.begin(), cx2.end(), 2 * xb) - cx2.begin()) - 1;
        return {lo, hi};
    }
    inline void addVRun(int colRep, ll ya, ll yb) {
        auto rr = rowRange(ya, yb);
        vruns.push_back({colRep, rr.first, rr.second});
    }
    inline void addHRun(int rowRep, ll xa, ll xb) {
        auto cr = colRange(xa, xb);
        hruns.push_back({rowRep, cr.first, cr.second});
    }

    void buildPolygon() {
        pts.clear();
        pts.reserve(n + 1);
        ll x = 0, y = 0;
        pts.push_back({x, y});
        for (int i = 0; i < n; i++) {
            if ((i & 1) == 0) x += a[i]; else y += a[i];
            pts.push_back({x, y});
        }
        hedges.clear();
        vedges.clear();
        for (int i = 0; i < n; i++) {
            ll x1 = pts[i].first, y1 = pts[i].second;
            ll x2 = pts[i + 1].first, y2 = pts[i + 1].second;
            if (y1 == y2) {
                if (x1 != x2) hedges.push_back({y1, min(x1, x2), max(x1, x2)});
            } else if (x1 == x2) {
                if (y1 != y2) vedges.push_back({x1, min(y1, y2), max(y1, y2)});
            }
        }
        xs.clear(); ys.clear();
        for (auto &p : pts) { xs.push_back(p.first); ys.push_back(p.second); }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        mx = (int)xs.size(); my = (int)ys.size();
    }

    void buildAxes() {
        cx2.clear(); colKind.clear(); colIdx.clear();
        for (int k = 0; k < mx; k++) {
            cx2.push_back(2 * xs[k]); colKind.push_back(0); colIdx.push_back(k);
            if (k + 1 < mx && xs[k + 1] - xs[k] > 1) {
                cx2.push_back(xs[k] + xs[k + 1]); colKind.push_back(1); colIdx.push_back(k);
            }
        }
        ry2.clear(); rowKind.clear(); rowIdx.clear();
        for (int k = 0; k < my; k++) {
            ry2.push_back(2 * ys[k]); rowKind.push_back(0); rowIdx.push_back(k);
            if (k + 1 < my && ys[k + 1] - ys[k] > 1) {
                ry2.push_back(ys[k] + ys[k + 1]); rowKind.push_back(1); rowIdx.push_back(k);
            }
        }
        C = (int)cx2.size();
        R = (int)ry2.size();
        xSlabs = max(0, mx - 1);
        yBands = max(0, my - 1);
        inside.assign((size_t)xSlabs * yBands, 0);
        colBoundaryRep.assign(mx, -1);
        colSlabRep.assign(max(0, mx - 1), -1);
        for (int i = 0; i < C; i++) {
            if (colKind[i] == 0) colBoundaryRep[colIdx[i]] = i;
            else colSlabRep[colIdx[i]] = i;
        }
        rowBoundaryRep.assign(my, -1);
        rowSlabRep.assign(max(0, my - 1), -1);
        for (int j = 0; j < R; j++) {
            if (rowKind[j] == 0) rowBoundaryRep[rowIdx[j]] = j;
            else rowSlabRep[rowIdx[j]] = j;
        }
    }

    void buildRuns() {
        hruns.clear();
        vruns.clear();
        // open x-slabs: horizontal edges crossing the slab give vertical intervals
        for (int k = 0; k + 1 < mx; k++) {
            ll xl = xs[k], xr = xs[k + 1];
            vector<ll> hits;
            hits.reserve(hedges.size() / 2 + 1);
            for (auto &e : hedges) {
                if (e.xl <= xl && e.xr >= xr) hits.push_back(e.y);
            }
            sort(hits.begin(), hits.end());
            int rep = colSlabRep[k];
            for (size_t t = 0; t + 1 < hits.size(); t += 2) {
                ll ya = hits[t], yb = hits[t + 1];
                int ia = yIndexOf(ya), ib = yIndexOf(yb);
                for (int band = ia; band < ib; band++) cell(k, band) = 1;
                if (rep >= 0) addVRun(rep, ya, yb);
            }
        }
        // vertical boundary edges covering y bands
        vector<vector<unsigned char>> vbcover(mx, vector<unsigned char>(max(0, my - 1), 0));
        for (auto &e : vedges) {
            int k = xIndexOf(e.x);
            int ia = yIndexOf(e.yl), ib = yIndexOf(e.yr);
            for (int band = ia; band < ib; band++) vbcover[k][band] = 1;
        }
        for (int k = 0; k < mx; k++) {
            int rep = colBoundaryRep[k];
            auto covered = [&](int b) -> bool {
                if (vbcover[k][b]) return true;
                if (k < mx - 1 && cellVal(k, b)) return true;
                if (k > 0 && cellVal(k - 1, b)) return true;
                return false;
            };
            int band = 0;
            while (band < my - 1) {
                if (!covered(band)) { band++; continue; }
                int bL = band;
                while (band + 1 < my - 1 && covered(band + 1)) band++;
                addVRun(rep, ys[bL], ys[band + 1]);
                band++;
            }
        }
        // open y-slabs: vertical edges crossing the slab give horizontal intervals
        for (int k = 0; k + 1 < my; k++) {
            ll yl = ys[k], yr = ys[k + 1];
            vector<ll> hits;
            hits.reserve(vedges.size() / 2 + 1);
            for (auto &e : vedges) {
                if (e.yl <= yl && e.yr >= yr) hits.push_back(e.x);
            }
            sort(hits.begin(), hits.end());
            int rep = rowSlabRep[k];
            if (rep >= 0) {
                for (size_t t = 0; t + 1 < hits.size(); t += 2) {
                    addHRun(rep, hits[t], hits[t + 1]);
                }
            }
        }
        // horizontal boundary edges covering x bands
        vector<vector<unsigned char>> hbcover(my, vector<unsigned char>(max(0, mx - 1), 0));
        for (auto &e : hedges) {
            int k = yIndexOf(e.y);
            int ia = xIndexOf(e.xl), ib = xIndexOf(e.xr);
            for (int band = ia; band < ib; band++) hbcover[k][band] = 1;
        }
        for (int k = 0; k < my; k++) {
            int rep = rowBoundaryRep[k];
            auto covered = [&](int b) -> bool {
                if (hbcover[k][b]) return true;
                if (k < my - 1 && cellVal(b, k)) return true;
                if (k > 0 && cellVal(b, k - 1)) return true;
                return false;
            };
            int band = 0;
            while (band < mx - 1) {
                if (!covered(band)) { band++; continue; }
                int bL = band;
                while (band + 1 < mx - 1 && covered(band + 1)) band++;
                addHRun(rep, xs[bL], xs[band + 1]);
                band++;
            }
        }
    }

    ll solve() {
        buildPolygon();
        buildAxes();
        buildRuns();
#ifdef OFBEAT_STATS
        {
            long long hc = 0, vc = 0;
            for (auto &h : hruns) hc += h.r - h.l + 1;
            for (auto &v : vruns) vc += v.t - v.b + 1;
            fprintf(stderr, "STATS C=%d R=%d Hruns=%zu Vruns=%zu Hcells=%lld Vcells=%lld\n",
                    C, R, hruns.size(), vruns.size(), hc, vc);
        }
#endif
        vector<unsigned char>().swap(inside);

        ll minV;
        {
            CoverSolver cs1;
            minV = cs1.solve(C, R, hruns, vruns);
        }

        vector<HRunInit> hrT;
        vector<VRunInit> vrT;
        hrT.reserve(vruns.size());
        for (auto &v : vruns) hrT.push_back({v.col, v.b, v.t});
        vrT.reserve(hruns.size());
        for (auto &h : hruns) vrT.push_back({h.row, h.l, h.r});
        ll minH;
        {
            CoverSolver cs2;
            minH = cs2.solve(R, C, hrT, vrT);
        }
        return minV + minH;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        Solver s;
        if (!(cin >> s.n)) break;
        s.a.resize(s.n);
        for (int i = 0; i < s.n; i++) cin >> s.a[i];
        cout << s.solve() << "\n";
    }
    return 0;
}
