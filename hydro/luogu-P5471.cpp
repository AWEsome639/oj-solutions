#include <bits/stdc++.h>
using namespace std;

// Fast input for large data.
namespace io {
    static const int BUFSZ = 1 << 20;
    static char buf[BUFSZ];
    static int blen = 0, bpos = 0;
    inline int gc() {
        if (bpos == blen) {
            blen = (int)fread(buf, 1, BUFSZ, stdin);
            bpos = 0;
            if (blen <= 0) return -1;
        }
        return (unsigned char)buf[bpos++];
    }
    inline bool readInt(int &out) {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
        if (c == -1) return false;
        int sgn = 1;
        if (c == '-') { sgn = -1; c = gc(); }
        int val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = gc(); }
        out = val * sgn;
        return true;
    }
}

static const int MAXN = 70010;
int cx[MAXN], cy[MAXN];

struct Device { int t, L, R, D, U; };

// Skip-deleted entries inside one segment tree node: jp[i] == i means alive.
static inline int findnext(vector<int> &jp, int v) {
    int r = v;
    while (jp[r] != r) r = jp[r];
    while (jp[v] != v) { int t = jp[v]; jp[v] = r; v = t; }
    return r;
}

int main() {
    int n, m, w, h;
    if (!io::readInt(n)) return 0;
    io::readInt(m); io::readInt(w); io::readInt(h);
    for (int i = 1; i <= n; ++i) { io::readInt(cx[i]); io::readInt(cy[i]); }

    vector<Device> dev((size_t)m);
    vector<vector<int> > cityDev((size_t)n + 1);
    for (int i = 0; i < m; ++i) {
        int p;
        io::readInt(p);
        io::readInt(dev[i].t); io::readInt(dev[i].L); io::readInt(dev[i].R);
        io::readInt(dev[i].D); io::readInt(dev[i].U);
        cityDev[p].push_back(i);
    }

    // Segment tree over x, every node stores its cities sorted by y.
    int W = 1;
    while (W < w) W <<= 1;
    int tot = W << 1;

    vector<vector<int> > segv((size_t)tot);
    for (int i = 1; i <= n; ++i) {
        int p = W + cx[i] - 1;
        while (p >= 1) { segv[p].push_back(i); p >>= 1; }
    }
    for (int p = 1; p < tot; ++p) {
        vector<int> &vv = segv[p];
        if (vv.size() > 1) {
            sort(vv.begin(), vv.end(), [](int a, int b) {
                if (cy[a] != cy[b]) return cy[a] < cy[b];
                return a < b;
            });
        }
    }

    // jp arrays for the skip lists, one per segment tree node.
    vector<vector<int> > jumpv((size_t)tot);
    for (int p = 0; p < tot; ++p) {
        int sz = (int)segv[p].size();
        jumpv[p].resize((size_t)sz + 1);
        for (int k = 0; k <= sz; ++k) jumpv[p][k] = k;
    }

    vector<long long> dist((size_t)n + 1, (long long)4e18);
    vector<char> doneCity((size_t)n + 1, 0);
    typedef pair<long long, int> pli;
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    dist[1] = 0;
    pq.push(make_pair(0LL, 1));

    // Take every still alive city with y in [D, U] inside node p, give it nd
    // and delete it. Events are processed in nondecreasing order, so the first
    // value that reaches a city is its final distance.
    auto relax = [&](int p, long long nd, int D, int U) {
        vector<int> &vv = segv[p];
        int sz = (int)vv.size();
        if (sz == 0) return;
        vector<int> &jp = jumpv[p];
        int lo = 0, hi = sz;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (cy[vv[mid]] < D) lo = mid + 1;
            else hi = mid;
        }
        int idx = findnext(jp, lo);
        while (idx < sz) {
            int id = vv[idx];
            if (cy[id] > U) break;
            jp[idx] = idx + 1;
            idx = findnext(jp, idx);
            if (nd < dist[id]) {
                dist[id] = nd;
                pq.push(make_pair(nd, id));
            }
        }
    };

    // Node ids 1..n are cities, ids n+1..n+m are devices.
    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        long long d = cur.first;
        int node = cur.second;
        if (node <= n) {
            if (doneCity[node] || dist[node] != d) continue;
            doneCity[node] = 1;
            vector<int> &cd = cityDev[node];
            for (size_t k = 0; k < cd.size(); ++k) {
                int di = cd[k];
                pq.push(make_pair(d + (long long)dev[di].t, n + 1 + di));
            }
        } else {
            int di = node - n - 1;
            Device &dv = dev[di];
            long long nd = d;
            int l = W + dv.L - 1, r = W + dv.R;
            int D = dv.D, U = dv.U;
            while (l < r) {
                if (l & 1) { relax(l, nd, D, U); ++l; }
                if (r & 1) { --r; relax(r, nd, D, U); }
                l >>= 1; r >>= 1;
            }
        }
    }

    string out;
    out.reserve((size_t)n * 12);
    char tmp[24];
    for (int i = 2; i <= n; ++i) {
        long long v = dist[i];
        int len = 0;
        if (v == 0) tmp[len++] = '0';
        else {
            while (v > 0) { tmp[len++] = (char)('0' + (int)(v % 10)); v /= 10; }
        }
        while (len > 0) out.push_back(tmp[--len]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
