#include <bits/stdc++.h>
using namespace std;

class FastInput {
    static const int SIZE = 1 << 20;
    char buf[SIZE];
    int pos = 0, len = 0;
public:
    bool readInt(int &out) {
        char c;
        do {
            if (pos == len) {
                len = (int)fread(buf, 1, SIZE, stdin);
                pos = 0;
                if (len == 0) return false;
            }
            c = buf[pos++];
        } while (c <= ' ');
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = buf[pos++];
        }
        int value = c - '0';
        while (true) {
            if (pos == len) {
                len = (int)fread(buf, 1, SIZE, stdin);
                pos = 0;
                if (len == 0) break;
            }
            c = buf[pos++];
            if (c <= ' ') break;
            value = value * 10 + (c - '0');
        }
        out = value * sign;
        return true;
    }
};

struct Solver {
    int P, Q;
    vector<int> h;

    bool visible(int sr, int sc, int tr, int tc) const {
        if (sr == tr && sc == tc) return true;

        const long long dx = 2LL * (tc - sc);
        const long long dy = 2LL * (tr - sr);
        const long long ax = llabs(dx), ay = llabs(dy);
        const int stepX = (dx > 0) - (dx < 0);
        const int stepY = (dy > 0) - (dy < 0);

        // u = t*D. Every crossing of a grid plane has integer u.
        const long long D = (ax ? ax : 1) * (ay ? ay : 1);
        const long long INF = (1LL << 60);
        const long long wx = ax ? D / ax : INF;
        const long long wy = ay ? D / ay : INF;
        long long nextX = wx, nextY = wy;

        const long long sz = 2LL * h[sr * Q + sc] + 1;
        const long long ez = 2LL * h[tr * Q + tc] + 1;
        const long long dz = ez - sz;
        const long long base = sz * D;

        int r = sr, c = sc;
        long long prevU = 0;
        long long prevZ = base;
        while (true) {
            const long long nextU = min(D, min(nextX, nextY));
            const long long nextZ = base + dz * nextU;
            const long long top = 2LL * h[r * Q + c] * D;
            // The segment has interior points below this cube's top iff
            // either end of the open cell interval is strictly below it.
            if (prevZ < top || nextZ < top) return false;
            if (nextU == D) return true;

            prevU = nextU;
            prevZ = nextZ;
            if (nextX < nextY) {
                c += stepX;
                nextX += 2 * wx;
            } else if (nextY < nextX) {
                r += stepY;
                nextY += 2 * wy;
            } else {
                // A grid vertex: only the two diagonal cells are entered;
                // the other two cells are merely touched and cannot block.
                c += stepX;
                r += stepY;
                nextX += 2 * wx;
                nextY += 2 * wy;
            }
        }
    }

    int run(int r1, int c1, int r2, int c2) {
        const int N = P * Q;
        const int start = r1 * Q + c1;
        const int target = r2 * Q + c2;
        if (start == target) return 0;

        vector<signed char> vis(N, -1);
        auto canSee = [&](int id) {
            if (vis[id] != -1) return vis[id] != 0;
            int r = id / Q, c = id % Q;
            bool ok = visible(r1, c1, r, c) || visible(r2, c2, r, c);
            vis[id] = ok ? 1 : 0;
            return ok;
        };

        vector<int> dist(N, -1), queue(N);
        int head = 0, tail = 0;
        dist[start] = 0;
        queue[tail++] = start;
        static const int DR[4] = {-1, 1, 0, 0};
        static const int DC[4] = {0, 0, -1, 1};
        while (head < tail) {
            int id = queue[head++];
            int r = id / Q, c = id % Q;
            int nextDist = dist[id] + 1;
            for (int k = 0; k < 4; ++k) {
                int nr = r + DR[k], nc = c + DC[k];
                if (nr < 0 || nr >= P || nc < 0 || nc >= Q) continue;
                int ni = nr * Q + nc;
                if (dist[ni] != -1) continue;
                int delta = h[ni] - h[id];
                if (delta > 1 || delta < -3 || !canSee(ni)) continue;
                if (ni == target) return nextDist;
                dist[ni] = nextDist;
                queue[tail++] = ni;
            }
        }
        return -1;
    }
};

int main() {
    FastInput in;
    int T;
    if (!in.readInt(T)) return 0;
    while (T--) {
        Solver solver;
        int r1, c1, r2, c2;
        in.readInt(solver.P);
        in.readInt(solver.Q);
        solver.h.resize(solver.P * solver.Q);
        for (int &x : solver.h) in.readInt(x);
        in.readInt(r1); in.readInt(c1); in.readInt(r2); in.readInt(c2);
        int answer = solver.run(r1 - 1, c1 - 1, r2 - 1, c2 - 1);
        if (answer < 0) {
            puts("Mission impossible!");
        } else {
            printf("The shortest path is %d steps long.\n", answer);
        }
    }
    return 0;
}
