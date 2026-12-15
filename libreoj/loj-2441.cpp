#include <bits/stdc++.h>
using namespace std;

class FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int pos, len;
    char getch() {
        if (pos >= len) {
            len = (int)fread(buf, 1, BUFSIZE, stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        return buf[pos++];
    }
public:
    FastScanner() : pos(0), len(0) {}
    bool nextToken(char *s) {
        char c;
        do {
            c = getch();
            if (!c) return false;
        } while (c <= ' ');
        int n = 0;
        while (c > ' ') {
            s[n++] = c;
            c = getch();
        }
        s[n] = 0;
        return true;
    }
    long long nextLongLong() {
        char c;
        do { c = getch(); } while (c <= ' ' && c);
        int sign = 1;
        if (c == '-') { sign = -1; c = getch(); }
        long long x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getch();
        }
        return x * sign;
    }
};

struct HeapNode {
    int l, r, dist, id;
    long long key, lazy;
};

static vector<HeapNode> hp;
static int hpTot = 0;

static inline void applyAdd(int t, long long d) {
    if (t) { hp[t].key += d; hp[t].lazy += d; }
}

static inline void pushDown(int t) {
    long long z = hp[t].lazy;
    if (z) {
        applyAdd(hp[t].l, z);
        applyAdd(hp[t].r, z);
        hp[t].lazy = 0;
    }
}

static int mergeHeap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (hp[a].key < hp[b].key) swap(a, b);
    pushDown(a);
    hp[a].r = mergeHeap(hp[a].r, b);
    if (hp[hp[a].l].dist < hp[hp[a].r].dist) swap(hp[a].l, hp[a].r);
    hp[a].dist = hp[hp[a].r].dist + 1;
    return a;
}

static int popRoot(int t) {
    pushDown(t);
    return mergeHeap(hp[t].l, hp[t].r);
}

static int newNode(long long key, int id) {
    ++hpTot;
    hp[hpTot].l = hp[hpTot].r = 0;
    hp[hpTot].dist = 1;
    hp[hpTot].id = id;
    hp[hpTot].key = key;
    hp[hpTot].lazy = 0;
    return hpTot;
}

struct GlobalEntry {
    long long val;
    int root, ver;
    bool operator<(const GlobalEntry &o) const {
        return val < o.val;
    }
};

int main() {
    FastScanner fs;
    char tok[8];
    if (!fs.nextToken(tok)) return 0;
    int n = atoi(tok);
    int maxNodes = n + 300000 + 5;
    hp.resize(maxNodes + 1);
    hp[0].l = hp[0].r = hp[0].dist = hp[0].id = 0;
    hp[0].key = hp[0].lazy = 0;

    vector<int> parent(n + 1), sz(n + 1), ver(n + 1);
    vector<int> head(n + 1), tail(n + 1), nxt(n + 1, 0);
    vector<int> heapRoot(n + 1, 0);
    vector<long long> base(n + 1), add(n + 1, 0), mx(n + 1);

    priority_queue<GlobalEntry> pq;

    for (int i = 1; i <= n; i++) {
        base[i] = fs.nextLongLong();
    }
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
        head[i] = tail[i] = i;
        nxt[i] = 0;
        mx[i] = base[i];
        ver[i] = 1;
        heapRoot[i] = newNode(base[i], i);
        pq.push(GlobalEntry{mx[i], i, ver[i]});
    }

    // iterative find with path compression
    auto findRoot = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != x) {
            int p = parent[x];
            parent[x] = r;
            x = p;
        }
        return r;
    };

    auto cleanRoot = [&](int r) {
        int h = heapRoot[r];
        while (h) {
            int u = hp[h].id;
            if (hp[h].key == base[u] + add[r]) break;
            h = popRoot(h);
        }
        heapRoot[r] = h;
    };

    long long gadd = 0;
    int Q = (int)fs.nextLongLong();
    for (int qi = 0; qi < Q; qi++) {
        fs.nextToken(tok);
        if (tok[0] == 'U') {
            int x = (int)fs.nextLongLong();
            int y = (int)fs.nextLongLong();
            int rx = findRoot(x), ry = findRoot(y);
            if (rx == ry) continue;
            if (sz[rx] < sz[ry]) swap(rx, ry);
            long long diff = add[ry] - add[rx];
            for (int u = head[ry]; u; u = nxt[u]) base[u] += diff;
            nxt[tail[rx]] = head[ry];
            tail[rx] = tail[ry];
            sz[rx] += sz[ry];
            parent[ry] = rx;
            heapRoot[rx] = mergeHeap(heapRoot[rx], heapRoot[ry]);
            heapRoot[ry] = 0;
            cleanRoot(rx);
            mx[rx] = hp[heapRoot[rx]].key;
            ++ver[rx];
            pq.push(GlobalEntry{mx[rx], rx, ver[rx]});
        } else if (tok[0] == 'A') {
            if (tok[1] == '1') {
                int x = (int)fs.nextLongLong();
                long long v = fs.nextLongLong();
                int r = findRoot(x);
                base[x] += v;
                long long cur = base[x] + add[r];
                heapRoot[r] = mergeHeap(heapRoot[r], newNode(cur, x));
                cleanRoot(r);
                long long nm = hp[heapRoot[r]].key;
                if (nm != mx[r]) {
                    mx[r] = nm;
                    ++ver[r];
                    pq.push(GlobalEntry{mx[r], r, ver[r]});
                }
            } else if (tok[1] == '2') {
                int x = (int)fs.nextLongLong();
                long long v = fs.nextLongLong();
                int r = findRoot(x);
                add[r] += v;
                applyAdd(heapRoot[r], v);
                mx[r] += v;
                ++ver[r];
                pq.push(GlobalEntry{mx[r], r, ver[r]});
            } else {
                long long v = fs.nextLongLong();
                gadd += v;
            }
        } else if (tok[0] == 'F') {
            if (tok[1] == '1') {
                int x = (int)fs.nextLongLong();
                int r = findRoot(x);
                printf("%lld\n", base[x] + add[r] + gadd);
            } else if (tok[1] == '2') {
                int x = (int)fs.nextLongLong();
                int r = findRoot(x);
                printf("%lld\n", mx[r] + gadd);
            } else {
                while (true) {
                    GlobalEntry g = pq.top();
                    if (parent[g.root] == g.root && ver[g.root] == g.ver) break;
                    pq.pop();
                }
                printf("%lld\n", pq.top().val + gadd);
            }
        }
    }
    return 0;
}
