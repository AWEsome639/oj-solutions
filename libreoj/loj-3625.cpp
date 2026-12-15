#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastScanner() : idx(0), size(0) {}
    inline char getch() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    bool readInt(long long &out) {
        char c;
        do {
            c = getch();
            if (!c) return false;
        } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = getch(); }
        long long val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getch();
        }
        out = neg ? -val : val;
        return true;
    }
};

struct P {
    long long x, y;
    P operator-(const P &o) const { return {x - o.x, y - o.y}; }
    P operator+(const P &o) const { return {x + o.x, y + o.y}; }
    bool operator<(const P &o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const P &o) const { return x == o.x && y == o.y; }
};

static inline __int128 cross(const P &a, const P &b) {
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
}

vector<P> convexHull(vector<P> &pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int m = (int)pts.size();
    if (m <= 2) return pts;
    vector<P> h(2 * m);
    int k = 0;
    for (int i = 0; i < m; i++) {
        while (k >= 2 && cross(h[k - 1] - h[k - 2], pts[i] - h[k - 2]) <= 0) k--;
        h[k++] = pts[i];
    }
    int lower = k + 1;
    for (int i = m - 2; i >= 0; i--) {
        while (k >= lower && cross(h[k - 1] - h[k - 2], pts[i] - h[k - 2]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return h;
}

static inline int halfPlane(const P &v) {
    return (v.y > 0 || (v.y == 0 && v.x > 0)) ? 0 : 1;
}

struct EdgeCmp {
    bool operator()(const P &a, const P &b) const {
        int ha = halfPlane(a), hb = halfPlane(b);
        if (ha != hb) return ha < hb;
        __int128 c = cross(a, b);
        if (c != 0) return c > 0;
        return false;
    }
};

int main() {
    FastScanner fs;
    long long Nll;
    if (!fs.readInt(Nll)) return 0;
    int N = (int)Nll;
    vector<P> edges;
    edges.reserve(200005);
    P start = {0, 0};
    vector<P> pts;
    for (int g = 0; g < N; g++) {
        long long Gll;
        fs.readInt(Gll);
        int G = (int)Gll;
        pts.resize(G);
        for (int i = 0; i < G; i++) {
            fs.readInt(pts[i].x);
            fs.readInt(pts[i].y);
        }
        vector<P> h = convexHull(pts);
        int H = (int)h.size();
        int low = 0;
        for (int i = 1; i < H; i++)
            if (h[i].y < h[low].y || (h[i].y == h[low].y && h[i].x < h[low].x)) low = i;
        start = start + h[low];
        for (int i = 0; i < H; i++) {
            P e = h[(low + i + 1) % H] - h[(low + i) % H];
            if (e.x != 0 || e.y != 0) edges.push_back(e);
        }
    }
    sort(edges.begin(), edges.end(), EdgeCmp());
    P cur = start;
    __int128 ans = (__int128)cur.x * cur.x + (__int128)cur.y * cur.y;
    for (size_t i = 0; i < edges.size(); i++) {
        cur = cur + edges[i];
        __int128 d = (__int128)cur.x * cur.x + (__int128)cur.y * cur.y;
        if (d > ans) ans = d;
    }
    // ans <= 2e18, fits in signed 64-bit; print via long long
    printf("%lld\n", (long long)ans);
    return 0;
}
// Time: O(total V log(total V)), Memory: O(total V)
