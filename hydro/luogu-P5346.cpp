#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static const int MAXNODE = 22000005;

int lc[MAXNODE], rc[MAXNODE], sumNode[MAXNODE];
int totNode = 0;

int update(int prev, int l, int r, int pos) {
    int cur = ++totNode;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    sumNode[cur] = sumNode[prev] + 1;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos);
    else rc[cur] = update(rc[prev], mid + 1, r, pos);
    return cur;
}

int kth(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int leftCount = sumNode[lc[u]] - sumNode[lc[v]];
    if (k <= leftCount) return kth(lc[u], lc[v], l, mid, k);
    return kth(rc[u], rc[v], mid + 1, r, k - leftCount);
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastScanner() : idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    template <typename T>
    bool readInt(T &out) {
        char c;
        T sign = 1;
        T num = 0;
        c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = getChar();
        }
        out = num * sign;
        return true;
    }
};

struct FastOutput {
    static const int BUFSIZE = 1 << 20;
    int idx;
    char buf[BUFSIZE];
    FastOutput() : idx(0) {}
    ~FastOutput() { flush(); }
    inline void flush() {
        if (idx) {
            fwrite(buf, 1, idx, stdout);
            idx = 0;
        }
    }
    inline void writeChar(char c) {
        if (idx >= BUFSIZE) flush();
        buf[idx++] = c;
    }
    template <typename T>
    void writeInt(T x) {
        if (x == 0) {
            writeChar('0');
            writeChar('\n');
            return;
        }
        if (x < 0) {
            writeChar('-');
            x = -x;
        }
        char s[24];
        int n = 0;
        while (x) {
            s[n++] = char('0' + x % 10);
            x /= 10;
        }
        while (n) writeChar(s[--n]);
        writeChar('\n');
    }
};

int main() {
    FastScanner fs;
    int n, q;
    if (!fs.readInt(n)) return 0;
    fs.readInt(q);

    vector<int> parent(n + 1, 0), depth(n + 1, 0), a(n + 1, 0);
    int maxDepth = 0;
    for (int i = 2; i <= n; ++i) {
        int f;
        fs.readInt(f);
        parent[i] = f;
        depth[i] = depth[f] + 1;
        if (depth[i] > maxDepth) maxDepth = depth[i];
    }
    for (int i = 1; i <= n; ++i) fs.readInt(a[i]);

    // compress intelligence values
    vector<int> vals(a.begin() + 1, a.begin() + n + 1);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    vector<int> r1(n + 1, 0), r2(n + 1, 0);
    vector<int> up1(n + 1, 0), up2(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        r1[i] = int(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        up1[i] = parent[i];
    }

    vector<int> tmp(n + 1, 0), ord(n + 1, 0), cnt(n + 2, 0);

    int K = 0;
    while ((1 << K) < maxDepth + 1) ++K;

    for (int step = 0; step < K; ++step) {
        // stable counting sort by second component y = r1[up1[v]]
        fill(cnt.begin(), cnt.end(), 0);
        for (int v = 1; v <= n; ++v) ++cnt[r1[up1[v]]];
        int sum = 1;
        for (int val = 0; val <= n; ++val) {
            int c = cnt[val];
            cnt[val] = sum;
            sum += c;
        }
        for (int v = 1; v <= n; ++v) {
            int y = r1[up1[v]];
            tmp[cnt[y]++] = v;
        }

        // stable counting sort by first component x = r1[v]
        fill(cnt.begin(), cnt.end(), 0);
        for (int v = 1; v <= n; ++v) ++cnt[r1[v]];
        sum = 1;
        for (int val = 0; val <= n; ++val) {
            int c = cnt[val];
            cnt[val] = sum;
            sum += c;
        }
        for (int i = 1; i <= n; ++i) {
            int v = tmp[i];
            int x = r1[v];
            ord[cnt[x]++] = v;
        }

        int newRank = 0;
        int px = -1, py = -1;
        for (int i = 1; i <= n; ++i) {
            int v = ord[i];
            int x = r1[v];
            int y = r1[up1[v]];
            if (x != px || y != py) {
                ++newRank;
                px = x;
                py = y;
            }
            r2[v] = newRank;
        }

        for (int v = 1; v <= n; ++v) up2[v] = up1[up1[v]];

        swap(r1, r2);
        swap(up1, up2);
    }

    // children lists are inserted at head, so each list is in decreasing index order
    vector<int> head(n + 1, -1), to(max(1, n), 0), nxt(max(1, n), 0);
    int ecnt = 0;
    for (int i = 2; i <= n; ++i) {
        int f = parent[i];
        to[ecnt] = i;
        nxt[ecnt] = head[f];
        head[f] = ecnt++;
    }

    vector<int> tin(n + 1, 0), tout(n + 1, 0), euler(n + 1, 0), iter(n + 1, 0);
    for (int i = 1; i <= n; ++i) iter[i] = head[i];

    int timer = 0;
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    tin[1] = ++timer;
    euler[timer] = 1;
    while (!st.empty()) {
        int u = st.back();
        int &e = iter[u];
        if (e != -1) {
            int v = to[e];
            e = nxt[e];
            tin[v] = ++timer;
            euler[timer] = v;
            st.push_back(v);
        } else {
            tout[u] = timer;
            st.pop_back();
        }
    }

    int maxARank = 0;
    for (int i = 1; i <= n; ++i) if (r1[i] > maxARank) maxARank = r1[i];

    vector<int> headGroup(maxARank + 1, 0), tailGroup(maxARank + 1, 0), nextGroup(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int v = euler[i];
        int r = r1[v];
        if (headGroup[r] == 0) {
            headGroup[r] = tailGroup[r] = v;
        } else {
            nextGroup[tailGroup[r]] = v;
            tailGroup[r] = v;
        }
    }

    vector<int> smartRank(n + 1, 0), nodeOfRank(n + 1, 0);
    int rankNow = 0;
    for (int r = maxARank; r >= 1; --r) {
        for (int v = headGroup[r]; v != 0; v = nextGroup[v]) {
            smartRank[v] = ++rankNow;
            nodeOfRank[rankNow] = v;
        }
    }

    vector<int> versionPath(n + 1, 0), versionEuler(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        versionPath[i] = update(versionPath[parent[i]], 1, n, smartRank[i]);
    }
    for (int i = 1; i <= n; ++i) {
        versionEuler[i] = update(versionEuler[i - 1], 1, n, smartRank[euler[i]]);
    }

    FastOutput fo;
    for (int qi = 0; qi < q; ++qi) {
        int type, x, k;
        fs.readInt(type);
        fs.readInt(x);
        if (type == 1) {
            fo.writeInt(smartRank[x]);
        } else if (type == 2) {
            fs.readInt(k);
            int ansRank = kth(versionPath[x], 0, 1, n, k);
            fo.writeInt(nodeOfRank[ansRank]);
        } else {
            fs.readInt(k);
            int ansRank = kth(versionEuler[tout[x]], versionEuler[tin[x] - 1], 1, n, k);
            fo.writeInt(nodeOfRank[ansRank]);
        }
    }

    return 0;
}
