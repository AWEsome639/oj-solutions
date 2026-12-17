#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;

static const int MAXNODE = 10000000;

static int *lc, *rc, *keyArr;
static int tot;
static int N, D, U, Q;
static vector<int> Hsort;
static vector<int> curRoot;
static vector<vector<pair<int,int> > > ver;

static inline unsigned priKey(int k) {
    unsigned z = (unsigned)k + 0x9e3779b9u;
    z = (z ^ (z >> 16)) * 0x85ebca6bu;
    z = (z ^ (z >> 13)) * 0xc2b2ae35u;
    z = z ^ (z >> 16);
    return z;
}

static inline int newNode(int k) {
    ++tot;
    keyArr[tot] = k; lc[tot] = 0; rc[tot] = 0;
    return tot;
}
static inline int cloneNode(int u) {
    ++tot;
    keyArr[tot] = keyArr[u]; lc[tot] = lc[u]; rc[tot] = rc[u];
    return tot;
}
static int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (priKey(keyArr[a]) > priKey(keyArr[b])) {
        int u = cloneNode(a);
        rc[u] = mergeTreap(rc[a], b);
        return u;
    } else {
        int u = cloneNode(b);
        lc[u] = mergeTreap(a, lc[b]);
        return u;
    }
}
static int insertTreap(int t, int k) {
    if (!t) return newNode(k);
    int u = cloneNode(t);
    if (k < keyArr[u]) {
        lc[u] = insertTreap(lc[u], k);
        int x = lc[u];
        if (priKey(keyArr[x]) > priKey(keyArr[u])) {
            int nu = cloneNode(lc[u]);
            lc[u] = rc[nu];
            rc[nu] = u;
            return nu;
        }
    } else if (k > keyArr[u]) {
        rc[u] = insertTreap(rc[u], k);
        int x = rc[u];
        if (priKey(keyArr[x]) > priKey(keyArr[u])) {
            int nu = cloneNode(rc[u]);
            rc[u] = lc[nu];
            lc[nu] = u;
            return nu;
        }
    }
    return u;
}
static int eraseTreap(int t, int k) {
    if (keyArr[t] == k) return mergeTreap(lc[t], rc[t]);
    int u = cloneNode(t);
    if (k < keyArr[u]) lc[u] = eraseTreap(lc[u], k);
    else rc[u] = eraseTreap(rc[u], k);
    return u;
}

static int stk[200005];
static int extractHeights(int root, int *out) {
    int cnt = 0, top = 0, cur = root;
    while (cur || top) {
        while (cur) { stk[top++] = cur; cur = lc[cur]; }
        cur = stk[--top];
        out[cnt++] = Hsort[keyArr[cur]];
        cur = rc[cur];
    }
    return cnt;
}
static int rootAt(int node, int day) {
    const vector<pair<int,int> > &v = ver[node];
    int lo = 0, hi = (int)v.size();
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (v[mid].first <= day) lo = mid + 1;
        else hi = mid;
    }
    return lo ? v[lo - 1].second : 0;
}

static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int bufLen = 0, bufPos = 0;
static inline int readInt() {
    char c;
    while (true) {
        if (bufPos >= bufLen) {
            bufLen = (int)read(0, buf, BUFSIZE);
            bufPos = 0;
            if (bufLen <= 0) return 0;
        }
        c = buf[bufPos++];
        if (c >= '0' && c <= '9') break;
    }
    int x = c - '0';
    while (true) {
        if (bufPos >= bufLen) {
            bufLen = (int)read(0, buf, BUFSIZE);
            bufPos = 0;
            if (bufLen <= 0) break;
        }
        c = buf[bufPos];
        if (c < '0' || c > '9') break;
        bufPos++;
        x = x * 10 + (c - '0');
    }
    return x;
}

int main() {
    lc = (int*)calloc(MAXNODE, sizeof(int));
    rc = (int*)calloc(MAXNODE, sizeof(int));
    keyArr = (int*)calloc(MAXNODE, sizeof(int));
    if (!lc || !rc || !keyArr) return 0;
    N = readInt(); D = readInt(); U = readInt(); Q = readInt();
    vector<int> H(N);
    for (int i = 0; i < N; i++) H[i] = readInt();
    vector<int> ord(N);
    for (int i = 0; i < N; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (H[a] != H[b]) return H[a] < H[b];
        return a < b;
    });
    vector<int> rk(N);
    Hsort.resize(N);
    for (int i = 0; i < N; i++) { rk[ord[i]] = i; Hsort[i] = H[ord[i]]; }
    curRoot.assign(N, 0);
    ver.assign(N, vector<pair<int,int> >());
    unordered_set<unsigned long long> active;
    active.reserve((size_t)U * 2 + 10);
    active.max_load_factor(0.7f);
    for (int i = 1; i <= U; i++) {
        int a = readInt(), b = readInt();
        unsigned long long ek = (a < b) ? (((unsigned long long)a << 32) | (unsigned)b)
                                        : (((unsigned long long)b << 32) | (unsigned)a);
        auto it = active.find(ek);
        if (it != active.end()) {
            active.erase(it);
            curRoot[a] = eraseTreap(curRoot[a], rk[b]);
            curRoot[b] = eraseTreap(curRoot[b], rk[a]);
        } else {
            active.insert(ek);
            curRoot[a] = insertTreap(curRoot[a], rk[b]);
            curRoot[b] = insertTreap(curRoot[b], rk[a]);
        }
        ver[a].push_back(make_pair(i, curRoot[a]));
        ver[b].push_back(make_pair(i, curRoot[b]));
    }
    int ansX[1005], ansY[1005];
    for (int qi = 0; qi < Q; qi++) {
        int x = readInt(), y = readInt(), v = readInt();
        int rx = rootAt(x, v), ry = rootAt(y, v);
        if (!rx || !ry) {
            printf("1000000000\n");
            fflush(stdout);
            continue;
        }
        int nx = extractHeights(rx, ansX);
        int ny = extractHeights(ry, ansY);
        int best = 1000000000;
        int i = 0, j = 0;
        while (i < nx && j < ny) {
            int d = ansX[i] - ansY[j];
            if (d < 0) { if (-d < best) best = -d; i++; }
            else { if (d < best) best = d; j++; }
            if (best == 0) break;
        }
        printf("%d\n", best);
        fflush(stdout);
    }
    return 0;
}
