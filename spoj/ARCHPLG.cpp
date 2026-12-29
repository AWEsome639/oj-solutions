#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

struct Rect {
    int xl, yd, xr, yu;
};

struct LocalEdge {
    int to;
    int dsq;
};

struct GlobalEdge {
    int to;
    long long w;
};

struct Island {
    string name;
    int w, h, b, base;
    vector<string> terminalName;
    vector<Point> point;
    vector<Rect> rect;
    vector<vector<LocalEdge>> adj;
    vector<int> walkCost;
    vector<int> parent;
};

static bool crossesInterior(const Point& a, const Point& b, const Rect& r) {
    long double lo = 0.0L, hi = 1.0L;
    int dx = b.x - a.x, dy = b.y - a.y;

    if (dx == 0) {
        if (a.x <= r.xl || a.x >= r.xr) return false;
    } else {
        long double t1 = (long double)(r.xl - a.x) / dx;
        long double t2 = (long double)(r.xr - a.x) / dx;
        if (t1 > t2) swap(t1, t2);
        lo = max(lo, t1);
        hi = min(hi, t2);
    }

    if (dy == 0) {
        if (a.y <= r.yd || a.y >= r.yu) return false;
    } else {
        long double t1 = (long double)(r.yd - a.y) / dy;
        long double t2 = (long double)(r.yu - a.y) / dy;
        if (t1 > t2) swap(t1, t2);
        lo = max(lo, t1);
        hi = min(hi, t2);
    }
    return lo < hi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        cin >> n;
        vector<Island> islands(n);
        unordered_map<string, int> islandId;
        int totalTerminals = 0;
        int maxCoord = 1;

        for (int i = 0; i < n; ++i) {
            Island& is = islands[i];
            int F;
            cin >> is.name >> is.w >> is.h >> is.b;
            is.base = totalTerminals;
            totalTerminals += is.b;
            islandId[is.name] = i;
            is.point.resize(is.b);
            is.terminalName.resize(is.b);
            maxCoord = max(maxCoord, max(is.w, is.h));
            for (int j = 0; j < is.b; ++j) {
                cin >> is.terminalName[j] >> is.point[j].x >> is.point[j].y;
                maxCoord = max(maxCoord, max(is.point[j].x, is.point[j].y));
            }
            cin >> F;
            is.rect.resize(F);
            for (int j = 0; j < F; ++j) {
                Rect& r = is.rect[j];
                cin >> r.xl >> r.yd >> r.xr >> r.yu;
                maxCoord = max(maxCoord, max(r.xr, r.yu));
                is.point.push_back({r.xl, r.yd});
                is.point.push_back({r.xl, r.yu});
                is.point.push_back({r.xr, r.yd});
                is.point.push_back({r.xr, r.yu});
            }
        }

        int maxSquare = 2 * maxCoord * maxCoord;
        vector<long double> squareRoot(maxSquare + 1);
        for (int i = 0; i <= maxSquare; ++i) squareRoot[i] = sqrtl((long double)i);

        vector<vector<GlobalEdge>> graph(totalTerminals);
        for (int i = 0; i < n; ++i) {
            Island& is = islands[i];
            int V = (int)is.point.size();
            is.adj.assign(V, {});
            for (int a = 0; a < V; ++a) {
                for (int c = a + 1; c < V; ++c) {
                    bool visible = true;
                    for (const Rect& r : is.rect) {
                        if (crossesInterior(is.point[a], is.point[c], r)) {
                            visible = false;
                            break;
                        }
                    }
                    if (!visible) continue;
                    int dx = is.point[a].x - is.point[c].x;
                    int dy = is.point[a].y - is.point[c].y;
                    int dsq = dx * dx + dy * dy;
                    is.adj[a].push_back({c, dsq});
                    is.adj[c].push_back({a, dsq});
                }
            }

            is.walkCost.assign(is.b * is.b, INT_MAX);
            is.parent.assign(is.b * V, -1);
            vector<long double> dist(V);
            vector<int> par(V);
            for (int s = 0; s < is.b; ++s) {
                fill(dist.begin(), dist.end(), numeric_limits<long double>::infinity());
                fill(par.begin(), par.end(), -1);
                priority_queue<pair<long double, int>, vector<pair<long double, int>>,
                               greater<pair<long double, int>>> pq;
                dist[s] = 0;
                par[s] = s;
                pq.push({0, s});
                while (!pq.empty()) {
                    auto cur = pq.top();
                    pq.pop();
                    long double d = cur.first;
                    int u = cur.second;
                    if (d != dist[u]) continue;
                    for (const LocalEdge& e : is.adj[u]) {
                        long double nd = d + squareRoot[e.dsq];
                        if (nd < dist[e.to]) {
                            dist[e.to] = nd;
                            par[e.to] = u;
                            pq.push({nd, e.to});
                        }
                    }
                }
                for (int v = 0; v < V; ++v) is.parent[s * V + v] = par[v];
                for (int t = 0; t < is.b; ++t) {
                    if (!isfinite(dist[t])) continue;
                    int cost = (int)ceill(dist[t]);
                    is.walkCost[s * is.b + t] = cost;
                    if (s != t) graph[is.base + s].push_back({is.base + t, cost});
                }
            }
        }

        int m;
        cin >> m;
        auto terminalId = [&](const string& islandName, const string& terminalName) {
            int i = islandId.find(islandName)->second;
            const Island& is = islands[i];
            for (int j = 0; j < is.b; ++j) {
                if (is.terminalName[j] == terminalName) return is.base + j;
            }
            return -1;
        };
        for (int i = 0; i < m; ++i) {
            string a, ai, b, bi;
            long long w;
            cin >> a >> ai >> b >> bi >> w;
            int u = terminalId(ai, a), v = terminalId(bi, b);
            graph[u].push_back({v, w});
            graph[v].push_back({u, w});
        }
        string startName, startIsland, goalName, goalIsland;
        cin >> startName >> startIsland >> goalName >> goalIsland;
        int start = terminalId(startIsland, startName);
        int goal = terminalId(goalIsland, goalName);

        const long long INF = numeric_limits<long long>::max();
        vector<long long> dist(totalTerminals, INF);
        vector<int> previous(totalTerminals, -1);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<pair<long long, int>>> pq;
        dist[start] = 0;
        pq.push({0, start});
        while (!pq.empty()) {
            auto cur = pq.top();
            pq.pop();
            long long d = cur.first;
            int u = cur.second;
            if (d != dist[u]) continue;
            if (u == goal) break;
            for (const GlobalEdge& e : graph[u]) {
                if (d > INF - e.w) continue;
                long long nd = d + e.w;
                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    previous[e.to] = u;
                    pq.push({nd, e.to});
                }
            }
        }

        if (dist[goal] == INF) {
            cout << "case " << tc << " N\n\n";
            continue;
        }
        vector<int> route;
        for (int v = goal; v != -1; v = previous[v]) {
            route.push_back(v);
            if (v == start) break;
        }
        reverse(route.begin(), route.end());

        cout << "case " << tc << " Y\n" << dist[goal] << '\n';
        for (int k = 0; k < (int)route.size(); ++k) {
            int global = route[k];
            int ii = 0;
            while (ii + 1 < n && islands[ii + 1].base <= global) ++ii;
            const Island& is = islands[ii];
            int local = global - is.base;
            if (k > 0 && route[k - 1] >= is.base && route[k - 1] < is.base + is.b) {
                int from = route[k - 1] - is.base;
                vector<int> walk;
                int cur = local;
                while (true) {
                    walk.push_back(cur);
                    if (cur == from) break;
                    cur = is.parent[from * (int)is.point.size() + cur];
                }
                reverse(walk.begin(), walk.end());
                for (int j = 1; j + 1 < (int)walk.size(); ++j) {
                    cout << is.point[walk[j]].x << ' ' << is.point[walk[j]].y << '\n';
                }
            }
            cout << is.terminalName[local] << ' ' << is.name << '\n';
        }
        cout << '\n';
    }
    return 0;
}
