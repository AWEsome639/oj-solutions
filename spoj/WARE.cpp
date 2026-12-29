// SPOJ WARE - The Warehouse
// BFS over states: (standing-box heights per cell, fallen-box occupancy mask, agent position).
// Cell encoding: 2 bits per cell for standing boxes (0=empty, 1=h2, 2=h3, 3=h4),
// plus a 64-bit mask of cells covered by fallen boxes. The exit cell E is stored as a
// standing box but is never toppled (special-cased), and it blocks toppling like any box.
// Fallen boxes are walkable but never toppleable. Toppling height h requires the h cells
// in that direction to be empty and inside the grid; agent jumps one cell that way.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

struct Key { u64 a, b, c, p; }; // a: standing cells 0..31, b: cells 32..63, c: fallen mask, p: agent pos

static inline bool keyEmpty(const Key& k) { return (k.a | k.b | k.c | k.p) == 0; }
static inline bool keyEq(const Key& x, const Key& y) {
    return x.a == y.a && x.b == y.b && x.c == y.c && x.p == y.p;
}
static inline u64 mix(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static inline u64 hashKey(const Key& k) {
    return mix(k.a) ^ mix(k.b + 0x9e3779b97f4a7c15ULL)
         ^ mix(k.c + 0x517cc1b727220a95ULL) ^ mix(k.p + 0x2545f4914f6cdd1dULL);
}

// Open-addressing hash set of Keys (all-zero key is the empty sentinel; a real state
// always contains the exit box, so its key is never all-zero).
struct SeenSet {
    vector<Key> t;
    size_t mask, cnt;
    explicit SeenSet(size_t cap) {
        size_t s = 16;
        while (s < cap) s <<= 1;
        t.assign(s, Key{0, 0, 0, 0});
        mask = s - 1; cnt = 0;
    }
    void rehash() {
        vector<Key> nt(t.size() * 2, Key{0, 0, 0, 0});
        size_t nm = nt.size() - 1;
        for (const Key& k : t) {
            if (keyEmpty(k)) continue;
            size_t i = hashKey(k) & nm;
            while (!keyEmpty(nt[i])) i = (i + 1) & nm;
            nt[i] = k;
        }
        t.swap(nt); mask = nm;
    }
    // returns true if newly inserted
    bool insert(const Key& k) {
        if ((cnt + 1) * 10 >= t.size() * 6) rehash();
        size_t i = hashKey(k) & mask;
        while (!keyEmpty(t[i])) {
            if (keyEq(t[i], k)) return false;
            i = (i + 1) & mask;
        }
        t[i] = k; ++cnt;
        return true;
    }
};

static int n, exitPos;
static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

static inline int standVal(const Key& k, int cell) {
    return cell < 32 ? (int)((k.a >> (2 * cell)) & 3)
                     : (int)((k.b >> (2 * (cell - 32))) & 3);
}
static inline bool occupied(const Key& k, int cell) {
    return standVal(k, cell) != 0 || ((k.c >> cell) & 1);
}
static inline void clearStand(Key& k, int cell) {
    if (cell < 32) k.a &= ~(3ULL << (2 * cell));
    else k.b &= ~(3ULL << (2 * (cell - 32)));
}
static inline void setStand(Key& k, int cell, int v) {
    if (cell < 32) k.a |= (u64)v << (2 * cell);
    else k.b |= (u64)v << (2 * (cell - 32));
}

// returns min steps, or -1 if impossible
static int solve(const Key& start) {
    if ((int)start.p == exitPos) return 0;
    vector<Key> nodes;
    nodes.reserve(1 << 16);
    nodes.push_back(start);
    SeenSet seen(1 << 16);
    seen.insert(start);
    size_t head = 0;
    int dist = 0;
    while (head < nodes.size()) {
        size_t tail = nodes.size();
        ++dist;
        for (; head < tail; ++head) {
            const Key cur = nodes[head];
            int pos = (int)cur.p;
            int r = pos / n, c = pos % n;
            // 1) walk to an adjacent occupied cell
            for (int d = 0; d < 4; ++d) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                int q = nr * n + nc;
                if (!occupied(cur, q)) continue;
                Key nk = cur; nk.p = q;
                if (q == exitPos) return dist;
                if (seen.insert(nk)) nodes.push_back(nk);
            }
            // 2) topple the standing box under the agent (never the exit box)
            if (pos == exitPos) continue;
            int v = standVal(cur, pos);
            if (v == 0) continue; // shouldn't happen: agent stands on a box
            int h = v + 1;        // encoded 1,2,3 -> heights 2,3,4
            for (int d = 0; d < 4; ++d) {
                bool ok = true;
                int cells[4];
                for (int k = 1; k <= h; ++k) {
                    int nr = r + DR[d] * k, nc = c + DC[d] * k;
                    if (nr < 0 || nr >= n || nc < 0 || nc >= n) { ok = false; break; }
                    int q = nr * n + nc;
                    if (occupied(cur, q)) { ok = false; break; }
                    cells[k - 1] = q;
                }
                if (!ok) continue;
                Key nk = cur;
                clearStand(nk, pos);
                for (int k = 0; k < h; ++k) nk.c |= 1ULL << cells[k];
                nk.p = pos + DR[d] * n + DC[d];
                if ((int)nk.p == exitPos) return dist; // cannot actually happen (E occupied)
                if (seen.insert(nk)) nodes.push_back(nk);
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int i, j;
    while (cin >> n >> i >> j) {
        if (n == 0 && i == 0 && j == 0) break;
        vector<string> g(n);
        for (int r = 0; r < n; ++r) cin >> g[r];
        Key start{0, 0, 0, 0};
        exitPos = -1;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                char ch = g[r][c];
                int cell = r * n + c;
                if (ch == 'E') {
                    exitPos = cell;
                    setStand(start, cell, 1); // occupied, never toppled (special-cased)
                } else if (ch >= '2' && ch <= '4') {
                    setStand(start, cell, ch - '2' + 1);
                }
            }
        }
        start.p = (i - 1) * n + (j - 1);
        int ans = solve(start);
        if (ans < 0) cout << "Impossible.\n";
        else cout << ans << '\n';
    }
    return 0;
}