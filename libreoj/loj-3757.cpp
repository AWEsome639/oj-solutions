#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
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
    bool readInt(T &out) {
        char c;
        do {
            c = getChar();
            if (!c) return false;
        } while (c <= ' ');
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getChar();
        }
        out = val;
        return true;
    }
};

struct Edge {
    int to;
    int w;
    int next;
};

vector<int> head;
vector<Edge> edges;

inline void addEdge(int u, int v, int w) {
    Edge e;
    e.to = v;
    e.w = w;
    e.next = head[u];
    edges.push_back(e);
    head[u] = (int)edges.size() - 1;
}

struct Cmp {
    bool operator()(const pair<long long, int> &x, const pair<long long, int> &y) const {
        return x.first > y.first;
    }
};

int main() {
    FastScanner fs;
    int n;
    if (!fs.readInt(n)) return 0;
    int cells = n * n;
    int S = cells;
    int T = cells + 1;
    int V = cells + 2;
    head.assign(V, -1);
    edges.reserve((size_t)4 * n * (n + 1));
    if (cells > 0) {
        auto cell = [n](int r, int c) { return r * n + c; };

        // west -> east: dual edge from north face to south face
        for (int r = 0; r <= n; r++) {
            for (int c = 0; c < n; c++) {
                int w; fs.readInt(w);
                if (r == 0) addEdge(S, cell(0, c), w);
                else if (r == n) addEdge(cell(n - 1, c), T, w);
                else addEdge(cell(r - 1, c), cell(r, c), w);
            }
        }
        // north -> south: dual edge from east face to west face
        for (int r = 0; r < n; r++) {
            for (int c = 0; c <= n; c++) {
                int w; fs.readInt(w);
                if (c == 0) addEdge(cell(r, 0), T, w);
                else if (c == n) addEdge(S, cell(r, n - 1), w);
                else addEdge(cell(r, c), cell(r, c - 1), w);
            }
        }
        // east -> west: dual edge from south face to north face
        for (int r = 0; r <= n; r++) {
            for (int c = 0; c < n; c++) {
                int w; fs.readInt(w);
                if (r == 0) addEdge(cell(0, c), S, w);
                else if (r == n) addEdge(T, cell(n - 1, c), w);
                else addEdge(cell(r, c), cell(r - 1, c), w);
            }
        }
        // south -> north: dual edge from west face to east face
        for (int r = 0; r < n; r++) {
            for (int c = 0; c <= n; c++) {
                int w; fs.readInt(w);
                if (c == 0) addEdge(T, cell(r, 0), w);
                else if (c == n) addEdge(cell(r, n - 1), S, w);
                else addEdge(cell(r, c - 1), cell(r, c), w);
            }
        }

        const long long INF = (long long)4e18;
        vector<long long> dist(V, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int> >, Cmp> pq;
        dist[S] = 0;
        pq.push(make_pair(0LL, S));
        while (!pq.empty()) {
            pair<long long, int> cur = pq.top();
            pq.pop();
            long long d = cur.first;
            int u = cur.second;
            if (d != dist[u]) continue;
            if (u == T) break;
            for (int ei = head[u]; ei != -1; ei = edges[ei].next) {
                int v = edges[ei].to;
                long long nd = d + edges[ei].w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push(make_pair(nd, v));
                }
            }
        }
        printf("%lld\n", dist[T]);
    } else {
        printf("0\n");
    }
    return 0;
}
// Time: O(n^2 log n), Memory: O(n^2)
