#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

struct Point {
    ll x, y;
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

static i128 cross(const Point& a, const Point& b, const Point& c) {
    return (i128)(b.x - a.x) * (c.y - a.y) - (i128)(b.y - a.y) * (c.x - a.x);
}

static string toString(i128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) { s.push_back((char)('0' + (int)(v % 10))); v /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static ll readLong() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

int main() {
    int n = (int)readLong();
    if (n <= 0) return 0;
    vector<Point> p(n);
    for (int i = 0; i < n; i++) { p[i].x = readLong(); p[i].y = readLong(); }
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int m = (int)p.size();
    if (m < 3) { printf("0.0\n"); return 0; }
    vector<Point> h(2 * m);
    int k = 0;
    for (int i = 0; i < m; i++) {
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = m - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    int hs = k - 1;
    if (hs < 3) { printf("0.0\n"); return 0; }
    i128 area2 = 0;
    for (int i = 0; i < hs; i++) {
        const Point& a = h[i];
        const Point& b = h[(i + 1) % hs];
        area2 += (i128)a.x * b.y - (i128)a.y * b.x;
    }
    if (area2 < 0) area2 = -area2;
    i128 whole = area2 / 2;
    int rem = (int)(area2 % 2);
    string s = toString(whole);
    s += rem ? ".5" : ".0";
    puts(s.c_str());
    return 0;
}
