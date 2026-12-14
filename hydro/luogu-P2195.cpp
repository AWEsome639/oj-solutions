#include <bits/stdc++.h>
using namespace std;

// Maximum number of vertices and directed edge records.
const int MAXN = 300005;
const int MAXM = 600005;

int headArr[MAXN], toArr[MAXM], nextArr[MAXM], edgeCnt;
int parentArr[MAXN], rankArr[MAXN], diameterArr[MAXN];
int distArr[MAXN];
char seenArr[MAXN];
int queueArr[MAXN], componentArr[MAXN];

void addEdge(int u, int v) {
    ++edgeCnt;
    toArr[edgeCnt] = v;
    nextArr[edgeCnt] = headArr[u];
    headArr[u] = edgeCnt;
}

int findRoot(int x) {
    int r = x;
    while (parentArr[r] != r) r = parentArr[r];
    while (parentArr[x] != x) {
        int p = parentArr[x];
        parentArr[x] = r;
        x = p;
    }
    return r;
}

int uniteRoots(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return a;
    if (rankArr[a] < rankArr[b]) swap(a, b);
    parentArr[b] = a;
    if (rankArr[a] == rankArr[b]) ++rankArr[a];
    return a;
}

class FastInput {
    static const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE];
    int pos, len;
public:
    FastInput() : pos(0), len(0) {}
    inline char getChar() {
        if (pos >= len) {
            len = (int)fread(buffer, 1, BUFFER_SIZE, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buffer[pos++];
    }
    bool readInt(int &x) {
        char c = getChar();
        while (c && (c < '0' || c > '9') && c != '-') c = getChar();
        if (!c) return false;
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        x *= sign;
        return true;
    }
};

int main() {
    FastInput in;

    int n, m, q;
    if (!in.readInt(n)) return 0;
    in.readInt(m);
    in.readInt(q);

    for (int i = 1; i <= n; ++i) parentArr[i] = i;

    for (int i = 0; i < m; ++i) {
        int x, y;
        in.readInt(x);
        in.readInt(y);
        addEdge(x, y);
        addEdge(y, x);
        uniteRoots(x, y);
    }

    // Compute the initial diameter of every tree by two BFS traversals.
    memset(distArr, -1, sizeof(distArr));
    for (int s = 1; s <= n; ++s) {
        if (seenArr[s]) continue;

        int head = 0, tail = 0, compCnt = 0;
        queueArr[tail++] = s;
        distArr[s] = 0;
        seenArr[s] = 1;
        componentArr[compCnt++] = s;

        int farNode = s, farthestDist = 0;
        while (head < tail) {
            int u = queueArr[head++];
            if (distArr[u] > farthestDist) {
                farthestDist = distArr[u];
                farNode = u;
            }
            for (int e = headArr[u]; e; e = nextArr[e]) {
                int v = toArr[e];
                if (distArr[v] == -1) {
                    distArr[v] = distArr[u] + 1;
                    seenArr[v] = 1;
                    componentArr[compCnt++] = v;
                    queueArr[tail++] = v;
                }
            }
        }

        for (int i = 0; i < compCnt; ++i) distArr[componentArr[i]] = -1;

        head = 0;
        tail = 0;
        queueArr[tail++] = farNode;
        distArr[farNode] = 0;
        int currentDiameter = 0;

        while (head < tail) {
            int u = queueArr[head++];
            if (distArr[u] > currentDiameter) currentDiameter = distArr[u];
            for (int e = headArr[u]; e; e = nextArr[e]) {
                int v = toArr[e];
                if (distArr[v] == -1) {
                    distArr[v] = distArr[u] + 1;
                    queueArr[tail++] = v;
                }
            }
        }

        diameterArr[findRoot(s)] = currentDiameter;
    }

    string output;
    output.reserve((size_t)q * 9);

    for (int i = 0; i < q; ++i) {
        int op;
        in.readInt(op);
        if (op == 1) {
            int x;
            in.readInt(x);
            output += to_string(diameterArr[findRoot(x)]);
            output.push_back('\n');
        } else {
            int x, y;
            in.readInt(x);
            in.readInt(y);
            int rx = findRoot(x);
            int ry = findRoot(y);
            if (rx == ry) continue;

            int d1 = diameterArr[rx];
            int d2 = diameterArr[ry];
            int r1 = (d1 + 1) / 2;
            int r2 = (d2 + 1) / 2;
            int newDiameter = max(max(d1, d2), r1 + r2 + 1);

            if (rankArr[rx] < rankArr[ry]) swap(rx, ry);
            parentArr[ry] = rx;
            if (rankArr[rx] == rankArr[ry]) ++rankArr[rx];
            diameterArr[rx] = newDiameter;
        }
    }

    fwrite(output.c_str(), 1, output.size(), stdout);
    return 0;
}
