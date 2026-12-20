#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];

    FastScanner() : idx(0), size(0) {}

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }
        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = getChar();
        }
        out = num * sign;
        return true;
    }
};

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick() : n(0) {}
    explicit Fenwick(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }

    inline void add(int pos, int val) {
        for (int i = pos; i <= n; i += i & -i) bit[i] += val;
    }

    inline int sum(int pos) const {
        int res = 0;
        for (int i = pos; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
};

vector<int> buildSuffixArray(const vector<int> &s) {
    int n = (int)s.size();
    vector<int> p(n), c(n);

    int maxv = 0;
    for (int x : s) maxv = max(maxv, x);

    vector<int> cnt(maxv + 1, 0);
    for (int x : s) ++cnt[x];

    vector<int> pos(maxv + 2, 0);
    for (int i = 1; i <= maxv; ++i) pos[i] = pos[i - 1] + cnt[i - 1];
    for (int i = 0; i < n; ++i) p[pos[s[i]]++] = i;

    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[p[i]] != s[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }

    vector<int> pn(n), cn(n), cnt2(n), pos2(n);

    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; ++i) {
            int v = p[i] - len;
            if (v < 0) v += n;
            pn[i] = v;
        }

        fill(cnt2.begin(), cnt2.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt2[c[pn[i]]];

        pos2[0] = 0;
        for (int i = 1; i < classes; ++i) pos2[i] = pos2[i - 1] + cnt2[i - 1];

        for (int i = 0; i < n; ++i) {
            int cl = c[pn[i]];
            p[pos2[cl]++] = pn[i];
        }

        cn[p[0]] = 0;
        int newClasses = 1;
        for (int i = 1; i < n; ++i) {
            int cur1 = c[p[i]];
            int cur2 = c[(p[i] + len) % n];
            int prev1 = c[p[i - 1]];
            int prev2 = c[(p[i - 1] + len) % n];
            if (cur1 != prev1 || cur2 != prev2) ++newClasses;
            cn[p[i]] = newClasses - 1;
        }

        c.swap(cn);
        classes = newClasses;
        if (classes == n) break;
    }

    return p;
}

struct Gap {
    int a, b, cat;
};

int main() {
    FastScanner fs;

    int n = 0, m = 0;
    if (!fs.nextInt(n)) return 0;
    if (!fs.nextInt(m)) return 0;

    vector<vector<int>> names(2 * n);
    vector<vector<int>> queries(m);
    vector<int> values;
    values.reserve(300000);

    for (int i = 0; i < 2 * n; ++i) {
        int len = 0;
        fs.nextInt(len);
        names[i].resize(len);
        for (int j = 0; j < len; ++j) {
            int x = 0;
            fs.nextInt(x);
            names[i][j] = x;
            values.push_back(x);
        }
    }

    for (int i = 0; i < m; ++i) {
        int len = 0;
        fs.nextInt(len);
        queries[i].resize(len);
        for (int j = 0; j < len; ++j) {
            int x = 0;
            fs.nextInt(x);
            queries[i][j] = x;
            values.push_back(x);
        }
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    for (auto &v : names) {
        for (int &x : v) {
            x = int(lower_bound(values.begin(), values.end(), x) - values.begin()) + 1;
        }
    }
    for (auto &v : queries) {
        for (int &x : v) {
            x = int(lower_bound(values.begin(), values.end(), x) - values.begin()) + 1;
        }
    }

    int alphabetSize = (int)values.size();
    vector<int> seq;
    vector<int> color;
    seq.reserve(300001);
    color.reserve(300001);

    int sep = alphabetSize + 1;
    for (int i = 0; i < n; ++i) {
        for (int x : names[2 * i]) {
            seq.push_back(x);
            color.push_back(i);
        }
        seq.push_back(sep++);
        color.push_back(-1);

        for (int x : names[2 * i + 1]) {
            seq.push_back(x);
            color.push_back(i);
        }
        seq.push_back(sep++);
        color.push_back(-1);
    }

    seq.push_back(0);
    color.push_back(-1);

    int N = (int)seq.size();
    vector<int> sa = buildSuffixArray(seq);

    auto cmpPrefix = [&](const vector<int> &pat, int pos) -> int {
        int len = (int)pat.size();
        for (int i = 0; i < len; ++i) {
            int sp = pos + i;
            if (sp >= N) return 1;
            if (pat[i] != seq[sp]) return pat[i] < seq[sp] ? -1 : 1;
        }
        return 0;
    };

    vector<int> ql(m, -1), qr(m, -1);
    vector<int> matched;
    matched.reserve(m);

    for (int i = 0; i < m; ++i) {
        const vector<int> &pat = queries[i];

        int lo = 0, hi = N;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (cmpPrefix(pat, sa[mid]) <= 0) hi = mid;
            else lo = mid + 1;
        }
        int L = lo;

        lo = 0;
        hi = N;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (cmpPrefix(pat, sa[mid]) < 0) hi = mid;
            else lo = mid + 1;
        }
        int U = lo;

        if (L < U) {
            ql[i] = L;
            qr[i] = U - 1;
            matched.push_back(i);
        }
    }

    int Q = (int)matched.size();
    vector<int> distinct(m, 0);

    sort(matched.begin(), matched.end(), [&](int x, int y) {
        return qr[x] < qr[y];
    });

    Fenwick bit(N);
    vector<int> last(n, -1);
    int scan = 0;

    for (int id : matched) {
        int R = qr[id];
        while (scan <= R) {
            int cat = color[sa[scan]];
            if (cat >= 0) {
                if (last[cat] != -1) bit.add(last[cat] + 1, -1);
                bit.add(scan + 1, 1);
                last[cat] = scan;
            }
            ++scan;
        }
        distinct[id] = bit.sum(R + 1) - bit.sum(ql[id]);
    }

    vector<vector<int>> occ(n);
    for (int i = 0; i < N; ++i) {
        int cat = color[sa[i]];
        if (cat >= 0) occ[cat].push_back(i);
    }

    vector<Gap> gaps;
    gaps.reserve((size_t)100000 + n);

    for (int cat = 0; cat < n; ++cat) {
        const vector<int> &v = occ[cat];
        if (v.empty()) {
            gaps.push_back({0, N - 1, cat});
            continue;
        }

        int prev = -1;
        for (int p : v) {
            if (prev + 1 <= p - 1) {
                gaps.push_back({prev + 1, p - 1, cat});
            }
            prev = p;
        }
        if (prev + 1 <= N - 1) {
            gaps.push_back({prev + 1, N - 1, cat});
        }
    }

    vector<pair<int, int>> points;
    points.reserve(matched.size());
    for (int id : matched) points.push_back({ql[id], qr[id]});

    sort(points.begin(), points.end(), [](const pair<int, int> &x, const pair<int, int> &y) {
        if (x.first != y.first) return x.first > y.first;
        return x.second > y.second;
    });

    sort(gaps.begin(), gaps.end(), [](const Gap &x, const Gap &y) {
        return x.a > y.a;
    });

    vector<int> answerCats(n, Q);
    Fenwick bit2(N);
    size_t ptr = 0;

    for (const Gap &g : gaps) {
        while (ptr < points.size() && points[ptr].first >= g.a) {
            bit2.add(points[ptr].second + 1, 1);
            ++ptr;
        }
        int cnt = bit2.sum(g.b + 1);
        answerCats[g.cat] -= cnt;
    }

    string out;
    out.reserve((size_t)(m + n) * 8);

    for (int i = 0; i < m; ++i) {
        out += to_string(distinct[i]);
        out.push_back('\n');
    }
    for (int i = 0; i < n; ++i) {
        if (i) out.push_back(' ');
        out += to_string(answerCats[i]);
    }
    out.push_back('\n');

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
