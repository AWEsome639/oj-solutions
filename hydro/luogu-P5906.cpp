#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastScanner() : idx(0), size(0) {}

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = readChar();
        while (c && (c < '0' || c > '9') && c != '-') c = readChar();
        if (!c) return false;
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }
        long long num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = readChar();
        }
        out = (T)(num * sign);
        return true;
    }
};

struct Query {
    int l, r, id, block;
};

struct Change {
    int v, oldFirst, oldLast;
};

int main() {
    FastScanner fs;

    int n;
    if (!fs.nextInt(n)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) fs.nextInt(a[i]);

    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();
    for (int i = 0; i < n; ++i) {
        a[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
    }

    int m;
    fs.nextInt(m);

    int blockSize;
    if (m > 0) {
        blockSize = (int)(n / sqrt(2.0 * (double)m));
        if (blockSize < 1) blockSize = 1;
        if (blockSize > n) blockSize = n;
    } else {
        blockSize = n;
    }

    vector<Query> queries(m);
    for (int i = 0; i < m; ++i) {
        int l, r;
        fs.nextInt(l);
        fs.nextInt(r);
        --l;
        --r;
        queries[i] = Query{l, r, i, l / blockSize};
    }

    sort(queries.begin(), queries.end(), [](const Query &x, const Query &y) {
        if (x.block != y.block) return x.block < y.block;
        return x.r < y.r;
    });

    vector<int> first(K, -1), last(K, -1);
    vector<int> mark(K, -1), bruteFirst(K, 0);
    vector<int> touched;
    touched.reserve(n);

    vector<Change> changes;
    changes.reserve(blockSize + 5);

    vector<int> answer(m, 0);
    int stamp = 0;
    int qp = 0;

    while (qp < m) {
        int b = queries[qp].block;
        int border = min(n - 1, (b + 1) * blockSize - 1);

        int curR = border;
        int curAns = 0;

        while (qp < m && queries[qp].block == b) {
            const Query &q = queries[qp];

            if (q.r <= border) {
                ++stamp;
                int res = 0;
                for (int i = q.l; i <= q.r; ++i) {
                    int v = a[i];
                    if (mark[v] != stamp) {
                        mark[v] = stamp;
                        bruteFirst[v] = i;
                    } else {
                        int d = i - bruteFirst[v];
                        if (d > res) res = d;
                    }
                }
                answer[q.id] = res;
            } else {
                while (curR < q.r) {
                    ++curR;
                    int v = a[curR];
                    if (first[v] == -1) {
                        first[v] = last[v] = curR;
                        touched.push_back(v);
                    } else {
                        last[v] = curR;
                        int d = last[v] - first[v];
                        if (d > curAns) curAns = d;
                    }
                }

                int snapshot = curAns;
                changes.clear();

                for (int p = border; p >= q.l; --p) {
                    int v = a[p];
                    changes.push_back(Change{v, first[v], last[v]});

                    if (first[v] == -1) {
                        first[v] = last[v] = p;
                    } else {
                        first[v] = p;
                        int d = last[v] - first[v];
                        if (d > curAns) curAns = d;
                    }
                }

                answer[q.id] = curAns;

                for (int i = (int)changes.size() - 1; i >= 0; --i) {
                    first[changes[i].v] = changes[i].oldFirst;
                    last[changes[i].v] = changes[i].oldLast;
                }
                curAns = snapshot;
            }

            ++qp;
        }

        for (int v : touched) {
            first[v] = -1;
            last[v] = -1;
        }
        touched.clear();
    }

    string out;
    out.reserve((size_t)m * 8);
    for (int i = 0; i < m; ++i) {
        out += to_string(answer[i]);
        out.push_back('\n');
    }
    fwrite(out.c_str(), 1, out.size(), stdout);

    return 0;
}
