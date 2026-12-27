#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------------------
// Fast input: buffered reading of whitespace separated integers.
// ---------------------------------------------------------------------------
namespace fastio {

static const size_t BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static size_t ipos = 0;
static size_t ilen = 0;

static inline int nextChar() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, (size_t)BUFSZ, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// Reads one integer (optional sign). Returns false on end of input.
static inline bool readInt(long long &out) {
    int c = nextChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = nextChar();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = nextChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (long long)(c - '0');
        c = nextChar();
    }
    out = neg ? -x : x;
    return true;
}

}  // namespace fastio

// ---------------------------------------------------------------------------
// Lexicographically minimal topological order via Kahn's algorithm with a
// min-heap of all currently available (indegree zero) vertices.
// ---------------------------------------------------------------------------
int main() {
    long long tmpv = 0;

    if (!fastio::readInt(tmpv)) return 0;
    int n = (int)tmpv;
    if (n < 0) n = 0;

    if (!fastio::readInt(tmpv)) tmpv = 0;
    int m = (int)tmpv;
    if (m < 0) m = 0;

    // Store the arcs, count out-degrees and in-degrees.
    vector<int> eu;
    vector<int> ev;
    eu.reserve((size_t)m);
    ev.reserve((size_t)m);

    vector<int> outdeg((size_t)n + 2, 0);
    vector<int> indeg((size_t)n + 2, 0);

    for (int i = 0; i < m; i++) {
        long long a = 0, b = 0;
        if (!fastio::readInt(a)) a = 0;
        if (!fastio::readInt(b)) b = 0;
        // Ignore arcs with endpoints outside 1..n (defensive, keeps memory ok).
        if (a < 1 || a > n || b < 1 || b > n) continue;
        eu.push_back((int)a);
        ev.push_back((int)b);
        outdeg[(size_t)a]++;
        indeg[(size_t)b]++;
    }

    const int ecnt = (int)eu.size();

    // Build a CSR (compressed adjacency) representation of the graph.
    vector<int> start((size_t)n + 2, 0);
    for (int v = 1; v <= n; v++) {
        start[(size_t)v + 1] = start[(size_t)v] + outdeg[(size_t)v];
    }
    vector<int> fillPos(start);  // copy of the starting offsets
    vector<int> adj((size_t)ecnt);
    for (int i = 0; i < ecnt; i++) {
        adj[(size_t)fillPos[(size_t)eu[(size_t)i]]++] = ev[(size_t)i];
    }

    // Kahn's algorithm with a min-heap.
    priority_queue<int, vector<int>, greater<int> > pq;
    for (int v = 1; v <= n; v++) {
        if (indeg[(size_t)v] == 0) pq.push(v);
    }

    vector<int> order;
    order.reserve((size_t)n);

    while (!pq.empty()) {
        int v = pq.top();
        pq.pop();
        order.push_back(v);
        for (int idx = start[(size_t)v]; idx < start[(size_t)v + 1]; idx++) {
            int u = adj[(size_t)idx];
            if (--indeg[(size_t)u] == 0) pq.push(u);
        }
    }

    if ((int)order.size() != n) {
        // Some vertices could not be processed: the graph contains a cycle.
        fputs("Sandro fails.\n", stdout);
        return 0;
    }

    // Fast output of the permutation.
    string out;
    out.reserve((size_t)n * 7 + 4);
    char buf[16];
    for (int i = 0; i < (int)order.size(); i++) {
        if (i) out.push_back(' ');
        int x = order[(size_t)i];
        int len = 0;
        if (x == 0) {
            buf[len++] = '0';
        } else {
            while (x > 0) {
                buf[len++] = (char)('0' + x % 10);
                x /= 10;
            }
        }
        while (len > 0) out.push_back(buf[--len]);
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
