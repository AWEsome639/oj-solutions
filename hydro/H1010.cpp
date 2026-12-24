#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int SZ = 1 << 20;
    int idx, size;
    char buf[SZ];
    FastScanner() : idx(0), size(0) {}
    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (!size) return 0;
        }
        return buf[idx++];
    }
    template <class T>
    bool nextInt(T &out) {
        char c = readChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = readChar();
            if (!c) return false;
        }
        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }
        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = readChar();
        }
        out = num * sign;
        return true;
    }
};

struct FastOutput {
    static const int SZ = 1 << 20;
    int idx;
    char buf[SZ];
    FastOutput() : idx(0) {}
    ~FastOutput() { flush(); }
    inline void flush() {
        if (idx) {
            fwrite(buf, 1, idx, stdout);
            idx = 0;
        }
    }
    inline void push(char c) {
        if (idx == SZ) flush();
        buf[idx++] = c;
    }
    void writeLong(long long x) {
        if (x == 0) {
            push('0');
            push('\n');
            return;
        }
        if (x < 0) {
            push('-');
            x = -x;
        }
        char s[24];
        int n = 0;
        while (x) {
            s[n++] = char('0' + x % 10);
            x /= 10;
        }
        while (n--) push(s[n]);
        push('\n');
    }
};

struct Line {
    long long k, b;
    long long eval(long long x) const {
        return k * x + b;
    }
};

static bool cmpLine(const Line &p, const Line &q) {
    if (p.k != q.k) return p.k < q.k;
    return p.b > q.b;
}

// check whether middle line is useless on the upper hull
static inline bool bad(const Line &l1, const Line &l2, const Line &l3) {
    return (__int128)(l1.b - l2.b) * (l3.k - l2.k) >=
           (__int128)(l2.b - l3.b) * (l2.k - l1.k);
}

vector<Line> buildHull(vector<Line> &lines) {
    sort(lines.begin(), lines.end(), cmpLine);
    vector<Line> hull;
    hull.reserve(lines.size());
    for (const Line &ln : lines) {
        if (!hull.empty() && hull.back().k == ln.k) continue;
        while (hull.size() >= 2 &&
               bad(hull[hull.size() - 2], hull[hull.size() - 1], ln)) {
            hull.pop_back();
        }
        hull.push_back(ln);
    }
    return hull;
}

long long queryHull(const vector<Line> &hull, long long x) {
    int lo = 0, hi = (int)hull.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (hull[mid].eval(x) <= hull[mid + 1].eval(x)) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return hull[lo].eval(x);
}

int main() {
    static FastScanner fs;
    static FastOutput out;

    int n, Q;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(Q);

    vector<Line> maxLines(n);
    vector<Line> minLines(n);

    for (int i = 0; i < n; ++i) {
        long long a, b;
        fs.nextInt(a);
        fs.nextInt(b);
        maxLines[i] = {a, b};
        minLines[i] = {-a, -b};
    }

    vector<Line> upperHull = buildHull(maxLines);
    vector<Line> lowerHullHelper = buildHull(minLines);

    for (int i = 0; i < Q; ++i) {
        long long x;
        fs.nextInt(x);
        long long ans;
        if (x > 0) {
            ans = x * queryHull(upperHull, x);
        } else if (x < 0) {
            long long mx = queryHull(lowerHullHelper, x);
            ans = -x * mx;
        } else {
            ans = 0;
        }
        out.writeLong(ans);
    }

    out.flush();
    return 0;
}
