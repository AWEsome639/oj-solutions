#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

struct Placement {
    int m0, m1, m2;
    ll cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M, K;
        if (!(cin >> N >> M >> K)) break;
        vector<vector<int>> grid(N, vector<int>(M));
        for (int i = 0; i < N; i++)
            for (int j = 0; j < M; j++) cin >> grid[i][j];
        struct Tile { int form, cost; vector<int> paint; };
        vector<Tile> tiles(K);
        for (int k = 0; k < K; k++) {
            int form, cost;
            cin >> form >> cost;
            tiles[k].form = form;
            tiles[k].cost = cost;
            int cnt = (form == 1 ? 1 : (form == 2 ? 2 : 3));
            tiles[k].paint.resize(cnt);
            for (int t = 0; t < cnt; t++) cin >> tiles[k].paint[t];
        }
        // generate placements for each anchor cell valid by geometry and colors
        // base shapes with label index
        auto shapeCells = [](int form) -> vector<array<int,3>> {
            // {r, c, label}
            if (form == 1) return {{0,0,0}};
            if (form == 2) return {{0,0,0},{0,1,1}};
            if (form == 3) return {{0,0,0},{0,1,1},{0,2,2}};
            return {{0,0,0},{0,1,1},{1,1,2}}; // form 4
        };
        vector<vector<vector<Placement>>> place(N, vector<vector<Placement>>(M));
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < M; c++) {
                map<tuple<int,int,int>, ll> best; // (sorted cell mask tuple? use key encoded cells) 
                for (auto &tile : tiles) {
                    auto base = shapeCells(tile.form);
                    int len = base.size();
                    // 4 rotations
                    for (int rot = 0; rot < 4; rot++) {
                        vector<array<int,3>> cells;
                        for (auto &e : base) {
                            int rr = e[0], cc = e[1], lbl = e[2];
                            for (int t = 0; t < rot; t++) {
                                int nr = cc, nc = -rr;
                                rr = nr; cc = nc;
                            }
                            cells.push_back({rr, cc, lbl});
                        }
                        int minr = INT_MAX, minc = INT_MAX;
                        for (auto &e : cells) { minr = min(minr, e[0]); minc = min(minc, e[1]); }
                        for (auto &e : cells) { e[0] -= minr; e[1] -= minc; }
                        // anchor cell must be at top row (offset 0) and mapped to (r,c)
                        for (int anchor = 0; anchor < len; anchor++) {
                            if (cells[anchor][0] != 0) continue;
                            int ac = cells[anchor][1];
                            bool ok = true;
                            int masks[3] = {0,0,0};
                            for (int t = 0; t < len; t++) {
                                int dr = cells[t][0];
                                int dc = cells[t][1] - ac;
                                int colr = r + dr, colc = c + dc;
                                if (colr < 0 || colr >= N || colc < 0 || colc >= M) { ok = false; break; }
                                if (grid[colr][colc] == 2) { ok = false; break; }
                                int wantColor = tile.paint[cells[t][2]];
                                if (grid[colr][colc] != wantColor) { ok = false; break; }
                                if (dr > 2) { ok = false; break; }
                                masks[dr] |= (1 << colc);
                            }
                            if (!ok) continue;
                            // key by masks colors already fixed; same occupancy masks from anchor
                            auto key = make_tuple(masks[0], masks[1], masks[2]);
                            auto it = best.find(key);
                            if (it == best.end() || tile.cost < it->second) best[key] = tile.cost;
                        }
                    }
                }
                for (auto &kv : best) {
                    int m0 = get<0>(kv.first), m1 = get<1>(kv.first), m2 = get<2>(kv.first);
                    place[r][c].push_back({m0, m1, m2, kv.second});
                }
            }
        }
        int full = (1 << M) - 1;
        vector<int> blockedMask(N + 2, 0);
        for (int r = 0; r < N; r++) {
            int m = 0;
            for (int c = 0; c < M; c++) if (grid[r][c] == 2) m |= (1 << c);
            blockedMask[r] = m;
        }
        for (int r = N; r < N + 2; r++) blockedMask[r] = full;
        int S = 1 << (2 * M);
        vector<ll> cur(S, INF), nxt(S, INF);
        vector<int> active, nactive;
        int initA = blockedMask[0];
        int initB = (N > 1 ? blockedMask[1] : full);
        int initState = initA | (initB << M);
        cur[initState] = 0;
        active.push_back(initState);
        for (int r = 0; r < N; r++) {
            fill(nxt.begin(), nxt.end(), INF);
            nactive.clear();
            for (int st : active) {
                ll baseCost = cur[st];
                if (baseCost >= INF) continue;
                int a = st & full;
                int b = (st >> M) & full;
                // DFS via explicit recursion function
                function<void(int,int,int,ll)> dfs = [&](int m0, int m1, int m2, ll addCost) {
                    if (m0 == full) {
                        int nb = m2 | blockedMask[r + 2];
                        int ns = m1 | (nb << M);
                        ll nc = baseCost + addCost;
                        if (nc < nxt[ns]) {
                            if (nxt[ns] >= INF) nactive.push_back(ns);
                            nxt[ns] = nc;
                        }
                        return;
                    }
                    int i = __builtin_ctz((~m0) & full);
                    for (const auto &p : place[r][i]) {
                        if ((m0 & p.m0) || (m1 & p.m1) || (m2 & p.m2)) continue;
                        dfs(m0 | p.m0, m1 | p.m1, m2 | p.m2, addCost + p.cost);
                    }
                };
                dfs(a, b, 0, 0);
            }
            cur.swap(nxt);
            active.swap(nactive);
        }
        int target = full | (full << M);
        ll ans = cur[target];
        cout << (ans >= INF / 2 ? -1 : ans) << "\n";
    }
    return 0;
}
