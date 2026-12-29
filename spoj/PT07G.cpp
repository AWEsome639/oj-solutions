#include <bits/stdc++.h>
using namespace std;

struct FastOutput {
    static const size_t CAP = 1u << 20;
    char buf[CAP];
    size_t len = 0;
    ~FastOutput() { flush(); }
    void flush() {
        if (len) {
            fwrite(buf, 1, len, stdout);
            len = 0;
        }
    }
    void put(char c) {
        if (len == CAP) flush();
        buf[len++] = c;
    }
    void number(long long x) {
        if (x < 0) {
            put('-');
            x = -x;
        }
        char tmp[24];
        int n = 0;
        do {
            tmp[n++] = char('0' + x % 10);
            x /= 10;
        } while (x);
        if (len + n > CAP) flush();
        while (n) buf[len++] = tmp[--n];
    }
};

struct SmallSolver {
    int n;
    uint32_t fullLabel, fullDiff;
    vector<uint32_t> adj;
    vector<int> color;
    vector<pair<int,int>> edges;
    vector<vector<int>> incident;
    vector<int> diffCount;
    int collisions = 0;
    uint32_t rngState = 2463534242u;
    uint32_t usedLabel, usedDiff, assigned;
    uint64_t nodes = 0;

    SmallSolver(int n, const vector<pair<int,int>>& e)
        : n(n), adj(n), color(n, -1), edges(e), incident(n), diffCount(n) {
        fullLabel = n == 32 ? ~0u : ((1u << n) - 1u);
        fullDiff = fullLabel ^ 1u;
        for (int i = 0; i < (int)edges.size(); ++i) {
            auto e = edges[i];
            adj[e.first] |= 1u << e.second;
            adj[e.second] |= 1u << e.first;
            incident[e.first].push_back(i);
            incident[e.second].push_back(i);
        }
    }

    uint32_t rnd() {
        rngState ^= rngState << 13;
        rngState ^= rngState >> 17;
        rngState ^= rngState << 5;
        return rngState;
    }

    void addDiff(int d) {
        if (diffCount[d]++ >= 1) ++collisions;
    }

    void removeDiff(int d) {
        if (--diffCount[d] >= 1) --collisions;
    }

    void swapVertices(int u, int v) {
        for (int id : incident[u]) {
            auto e = edges[id];
            removeDiff(abs(color[e.first] - color[e.second]));
        }
        for (int id : incident[v]) {
            auto e = edges[id];
            if ((e.first == u && e.second == v) || (e.first == v && e.second == u)) continue;
            removeDiff(abs(color[e.first] - color[e.second]));
        }
        swap(color[u], color[v]);
        for (int id : incident[u]) {
            auto e = edges[id];
            addDiff(abs(color[e.first] - color[e.second]));
        }
        for (int id : incident[v]) {
            auto e = edges[id];
            if ((e.first == u && e.second == v) || (e.first == v && e.second == u)) continue;
            addDiff(abs(color[e.first] - color[e.second]));
        }
    }

    void restartLocal() {
        for (int i = 0; i < n; ++i) color[i] = i;
        for (int i = n - 1; i > 0; --i) {
            int j = rnd() % (i + 1);
            swap(color[i], color[j]);
        }
        fill(diffCount.begin(), diffCount.end(), 0);
        collisions = 0;
        for (auto e : edges) addDiff(abs(color[e.first] - color[e.second]));
    }

    bool localSolve(int iterations) {
        int total = 0;
        while (total < iterations) {
            restartLocal();
            int bestSeen = collisions;
            int stale = 0;
            for (int step = 0; step < 500 && total < iterations; ++step, ++total) {
                if (collisions == 0) return true;
                int conflicted[26], nc = 0;
                for (int id = 0; id < n - 1; ++id) {
                    auto e = edges[id];
                    if (diffCount[abs(color[e.first] - color[e.second])] > 1) conflicted[nc++] = id;
                }
                auto ce = edges[conflicted[rnd() % nc]];
                int roots[2] = {ce.first, ce.second};
                int bestAfter = INT_MAX, bestU = -1, bestV = -1, ties = 0;
                for (int r = 0; r < 2; ++r) {
                    int u = roots[r];
                    for (int v = 0; v < n; ++v) if (u != v) {
                        swapVertices(u, v);
                        int after = collisions;
                        swapVertices(u, v);
                        if (after < bestAfter) {
                            bestAfter = after;
                            bestU = u;
                            bestV = v;
                            ties = 1;
                        } else if (after == bestAfter && rnd() % ++ties == 0) {
                            bestU = u;
                            bestV = v;
                        }
                    }
                }
                if (bestAfter <= collisions || rnd() % 100 < 12) {
                    swapVertices(bestU, bestV);
                } else {
                    int u = roots[rnd() & 1];
                    int v = rnd() % (n - 1);
                    if (v >= u) ++v;
                    swapVertices(u, v);
                }
                if (collisions < bestSeen) {
                    bestSeen = collisions;
                    stale = 0;
                } else if (++stale >= 120) {
                    break;
                }
            }
        }
        return collisions == 0;
    }

    bool simpleSolve() {
        int maxDegree = 0, center = 0, end = -1;
        for (int i = 0; i < n; ++i) {
            int d = __builtin_popcount(adj[i]);
            if (d > maxDegree) maxDegree = d, center = i;
            if (d == 1) end = i;
        }
        if (maxDegree == n - 1) {
            color[center] = 0;
            int c = 1;
            for (int i = 0; i < n; ++i) if (i != center) color[i] = c++;
            return true;
        }
        if (maxDegree <= 2) {
            vector<int> order;
            int prev = -1, v = end;
            while (v != -1) {
                order.push_back(v);
                uint32_t ns = adj[v] & ~(prev < 0 ? 0u : (1u << prev));
                prev = v;
                v = ns ? __builtin_ctz(ns) : -1;
            }
            for (int p = 0; p < n; ++p) color[order[p]] = (p & 1) ? n - 1 - p / 2 : p / 2;
            return true;
        }
        return false;
    }

    uint64_t searchNodes = 0, searchLimit = 0;
    bool searchAborted = false;

    bool descendingDfs(int cnt) {
        if (++searchNodes > searchLimit) {
            searchAborted = true;
            return false;
        }
        if (cnt == n) return true;
        int d = n - cnt;
        struct Move {
            int v, c, priority, degree;
        };
        vector<Move> moves;
        uint32_t unassigned = fullLabel ^ assigned;
        while (unassigned) {
            int v = __builtin_ctz(unassigned);
            unassigned &= unassigned - 1;
            uint32_t ns = adj[v] & assigned;
            if (!ns) continue;
            int u = __builtin_ctz(ns);
            int a = color[u];
            int choices[2] = {a - d, a + d};
            int priority = 0;
            for (int c : choices) priority += c >= 0 && c < n && !(usedLabel & (1u << c));
            int degree = __builtin_popcount(adj[v] & ~assigned);
            for (int c : choices) {
                if (c >= 0 && c < n && !(usedLabel & (1u << c))) {
                    moves.push_back({v, c, priority, degree});
                }
            }
        }
        sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
            if (a.priority != b.priority) return a.priority < b.priority;
            return a.degree > b.degree;
        });
        for (auto move : moves) {
            color[move.v] = move.c;
            usedLabel |= 1u << move.c;
            usedDiff |= 1u << d;
            assigned |= 1u << move.v;
            if (descendingDfs(cnt + 1)) return true;
            assigned ^= 1u << move.v;
            usedDiff ^= 1u << d;
            usedLabel ^= 1u << move.c;
            color[move.v] = -1;
            if (searchAborted) return false;
        }
        return false;
    }

    bool descendingSolve(uint64_t limit) {
        searchNodes = 0;
        searchLimit = limit;
        searchAborted = false;
        for (auto e : edges) {
            fill(color.begin(), color.end(), -1);
            usedLabel = (1u << 0) | (1u << (n - 1));
            usedDiff = 1u << (n - 1);
            assigned = (1u << e.first) | (1u << e.second);
            color[e.first] = 0;
            color[e.second] = n - 1;
            if (descendingDfs(2)) return true;
            if (searchAborted) return false;
        }
        return false;
    }

    uint32_t candidates(int v) const {
        uint32_t possible = 0;
        uint32_t ns = adj[v] & assigned;
        while (ns) {
            int u = __builtin_ctz(ns);
            ns &= ns - 1;
            uint32_t avail = fullLabel ^ usedLabel;
            int a = color[u];
            while (avail) {
                int c = __builtin_ctz(avail);
                avail &= avail - 1;
                int d = abs(c - a);
                if (d && !(usedDiff & (1u << d))) possible |= 1u << c;
            }
        }
        return possible;
    }

    bool dfs(int cnt) {
        ++nodes;
        if (cnt == n) return true;
        int bestV = -1, bestCount = INT_MAX, bestDegree = -1;
        uint32_t bestMask = 0;
        uint32_t unassigned = fullLabel ^ assigned;
        while (unassigned) {
            int v = __builtin_ctz(unassigned);
            unassigned &= unassigned - 1;
            if (!(adj[v] & assigned)) continue;
            uint32_t mask = candidates(v);
            int count = __builtin_popcount(mask);
            if (count == 0) return false;
            int degree = __builtin_popcount(adj[v] & ~assigned);
            if (count < bestCount || (count == bestCount && degree > bestDegree)) {
                bestV = v;
                bestCount = count;
                bestMask = mask;
                bestDegree = degree;
                if (count == 1 && degree > 1) break;
            }
        }
        if (bestV < 0) return false;

        // Larger differences first usually fixes the scarce extreme pairs early.
        while (bestMask) {
            int c = 31 - __builtin_clz(bestMask);
            bestMask &= ~(1u << c);
            int d = abs(c - color[__builtin_ctz(adj[bestV] & assigned)]);
            color[bestV] = c;
            usedLabel |= 1u << c;
            usedDiff |= 1u << d;
            assigned |= 1u << bestV;
            if (dfs(cnt + 1)) return true;
            assigned ^= 1u << bestV;
            usedDiff ^= 1u << d;
            usedLabel ^= 1u << c;
            color[bestV] = -1;
        }
        return false;
    }

    bool solve() {
        if (n == 1) {
            color[0] = 0;
            return true;
        }
        sort(edges.begin(), edges.end(), [&](auto a, auto b) {
            int da = __builtin_popcount(adj[a.first]) + __builtin_popcount(adj[a.second]);
            int db = __builtin_popcount(adj[b.first]) + __builtin_popcount(adj[b.second]);
            return da > db;
        });
        for (auto& list : incident) list.clear();
        for (int id = 0; id < n - 1; ++id) {
            incident[edges[id].first].push_back(id);
            incident[edges[id].second].push_back(id);
        }
        if (simpleSolve()) return true;
        if (descendingSolve(300000)) return true;
        if (localSolve(40000)) return true;
        // Complementation swaps 0 and n-1, so fixing one orientation is enough.
        for (auto e : edges) {
            fill(color.begin(), color.end(), -1);
            usedLabel = (1u << 0) | (1u << (n - 1));
            usedDiff = 1u << (n - 1);
            assigned = (1u << e.first) | (1u << e.second);
            color[e.first] = 0;
            color[e.second] = n - 1;
            if (dfs(2)) return true;
        }
        return false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    FastOutput out;
    while (T--) {
        int kind;
        cin >> kind;
        if (kind == 1) {
            int n;
            cin >> n;
            vector<pair<int,int>> edges;
            for (int i = 1; i < n; ++i) {
                int u, v;
                cin >> u >> v;
                edges.push_back({u - 1, v - 1});
            }
            SmallSolver solver(n, edges);
            bool ok = solver.solve();
            for (int i = 0; i < n; ++i) {
                if (i) out.put(' ');
                out.number(ok ? solver.color[i] : -1);
            }
            out.put('\n');
        } else {
            long long k, t;
            cin >> k >> t;
            long long m = t + 1;
            long long n = 1 + k * m;
            out.number(0);
            for (long long j = 1; j <= m; ++j) {
                for (long long i = 1; i <= k; ++i) {
                    long long c;
                    if (j & 1) c = (k - i + 1) * m - (j - 1) / 2;
                    else c = (i - 1) * m + j / 2;
                    out.put(' ');
                    out.number(c);
                }
            }
            (void)n;
            out.put('\n');
        }
    }
    out.flush();
    return 0;
}
