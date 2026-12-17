#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static const int HCAP = 1 << 20;
static ull hkey[HCAP];
static int hdep[HCAP];
static int hval[HCAP];

static inline ull mix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline void insert_hash(ull h, int d, int v) {
    ull z = mix64(h ^ (ull(d) * 0x9e3779b97f4a7c15ULL));
    int p = (int)(z & (HCAP - 1));
    while (hval[p]) {
        if (hkey[p] == h && hdep[p] == d) return;
        p = (p + 1) & (HCAP - 1);
    }
    hkey[p] = h;
    hdep[p] = d;
    hval[p] = v;
}

static inline int find_hash(ull h, int d) {
    ull z = mix64(h ^ (ull(d) * 0x9e3779b97f4a7c15ULL));
    int p = (int)(z & (HCAP - 1));
    while (hval[p]) {
        if (hkey[p] == h && hdep[p] == d) return hval[p];
        p = (p + 1) & (HCAP - 1);
    }
    return 0;
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;

    FastScanner() : idx(0), size(0) {}

    inline char get_char() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool next_int(T &out) {
        char c = get_char();
        while (c && c <= ' ') c = get_char();
        if (!c) return false;

        bool neg = false;
        if (c == '-') {
            neg = true;
            c = get_char();
        }

        T x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (T)(c - '0');
            c = get_char();
        }

        out = neg ? -x : x;
        return true;
    }
};

int main() {
    FastScanner fs;

    int n, m, q;
    if (!fs.next_int(n)) return 0;
    fs.next_int(m);
    fs.next_int(q);

    vector<int> fa(n + 1);
    vector<vector<int> > ch(n + 1);

    int root = 1;
    for (int i = 1; i <= n; ++i) {
        fs.next_int(fa[i]);
        if (fa[i] == 0) root = i;
        else ch[fa[i]].push_back(i);
    }

    vector<int> a(m);
    for (int i = 0; i < m; ++i) fs.next_int(a[i]);

    ull seed = (ull)chrono::steady_clock::now().time_since_epoch().count();
    seed ^= (ull)(uintptr_t)&seed * 0x9e3779b97f4a7c15ULL;

    ull base = mix64(seed) | 1ULL;
    if (base < 257ULL) base += 257ULL;
    if ((base & 1ULL) == 0) ++base;

    vector<ull> pw(m + 1);
    pw[0] = 1;
    for (int i = 1; i <= m; ++i) pw[i] = pw[i - 1] * base;

    vector<ull> hs(n + 1, 0);
    vector<int> dep(n + 1, 0);

    vector<int> st;
    st.reserve(n);
    st.push_back(root);
    insert_hash(0, 0, root);

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        ull hu = hs[u];
        int du = dep[u];
        int sz = (int)ch[u].size();

        for (int j = 0; j < sz; ++j) {
            int v = ch[u][j];
            ull hv = hu * base + (ull)(j + 1);

            hs[v] = hv;
            dep[v] = du + 1;

            insert_hash(hv, du + 1, v);
            st.push_back(v);
        }
    }

    int S = 1;
    while (S < m) S <<= 1;

    vector<ull> seg(2 * S, 0);
    vector<int> seglen(2 * S, 0);

    for (int i = 0; i < m; ++i) {
        seg[S + i] = (ull)a[i];
        seglen[S + i] = 1;
    }

    for (int p = S - 1; p >= 1; --p) {
        int lc = p << 1;
        int rc = lc | 1;
        int rl = seglen[rc];

        seglen[p] = seglen[lc] + rl;
        seg[p] = seg[lc] * pw[rl] + seg[rc];
    }

    string out;
    out.reserve((size_t)q * 8);

    for (int qi = 0; qi < q; ++qi) {
        int type;
        fs.next_int(type);

        if (type == 2) {
            int t, k;
            fs.next_int(t);
            fs.next_int(k);

            --t;
            int p = S + t;
            seg[p] = (ull)k;

            p >>= 1;
            while (p) {
                int lc = p << 1;
                int rc = lc | 1;
                int rl = seglen[rc];

                seg[p] = seg[lc] * pw[rl] + seg[rc];
                p >>= 1;
            }
        } else {
            int x, l, r;
            fs.next_int(x);
            fs.next_int(l);
            fs.next_int(r);

            int L = S + l - 1;
            int R = S + r;

            int leftNodes[40];
            int rightNodes[40];
            int ln = 0, rn = 0;

            while (L < R) {
                if (L & 1) leftNodes[ln++] = L++;
                if (R & 1) rightNodes[rn++] = --R;
                L >>= 1;
                R >>= 1;
            }

            ull curH = hs[x];
            int curD = dep[x];
            int curNode = x;
            bool stopped = false;

            for (int side = 0; side < 2 && !stopped; ++side) {
                int cnt = (side == 0 ? ln : rn);

                for (int id = 0; id < cnt; ++id) {
                    int p = (side == 0 ? leftNodes[id] : rightNodes[cnt - 1 - id]);
                    int len = seglen[p];

                    ull cand = curH * pw[len] + seg[p];
                    int y = find_hash(cand, curD + len);

                    if (y) {
                        curH = cand;
                        curD += len;
                        curNode = y;
                    } else {
                        while (p < S) {
                            int lc = p << 1;
                            int ll = seglen[lc];

                            ull c2 = curH * pw[ll] + seg[lc];
                            int yy = find_hash(c2, curD + ll);

                            if (yy) {
                                curH = c2;
                                curD += ll;
                                curNode = yy;
                                p = lc | 1;
                            } else {
                                p = lc;
                            }
                        }

                        stopped = true;
                        break;
                    }
                }
            }

            int v = curNode;
            char tmp[16];
            int tl = 0;

            do {
                tmp[tl++] = (char)('0' + v % 10);
                v /= 10;
            } while (v);

            while (tl) out.push_back(tmp[--tl]);
            out.push_back('\n');
        }
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
