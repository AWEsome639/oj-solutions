#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static int W, H, P, K;
static vector<vector<int>> cells;
static vector<int> blocks;
static vector<vector<ull>> compat;
static vector<int> pxOf, pyOf;
static vector<vector<long long>> candScore;
static vector<int> answerLocal;
static bool adjMat[26][26];
static vector<int> pixLabel;
static long long nodeBudget, nodesUsed;

static inline int bitCountVec(const vector<ull>& v) {
    int s = 0;
    for (ull x : v) s += __builtin_popcountll(x);
    return s;
}
static inline bool isEmptyVec(const vector<ull>& v) {
    for (ull x : v) if (x) return false;
    return true;
}

static bool propagate(vector<vector<ull>>& dom) {
    bool inq[26][26];
    memset(inq, 0, sizeof(inq));
    vector<pair<int,int>> q;
    q.reserve(K * K);
    for (int a = 0; a < K; ++a)
        for (int b = 0; b < K; ++b)
            if (a != b && !compat[a * K + b].empty()) {
                q.push_back({a, b}); inq[a][b] = true;
            }
    int head = 0;
    while (head < (int)q.size()) {
        int a = q[head].first, b = q[head].second;
        head++;
        inq[a][b] = false;
        if (isEmptyVec(dom[a]) || isEmptyVec(dom[b])) return false;
        bool changed = false;
        auto& da = dom[a];
        const auto& db = dom[b];
        for (int wi = 0; wi < blocks[a]; ++wi) {
            ull bits = da[wi];
            while (bits) {
                int t = __builtin_ctzll(bits);
                bits &= bits - 1;
                int ia = (wi << 6) + t;
                const ull* row = compat[a * K + b].data() + (size_t)ia * blocks[b];
                bool has = false;
                for (int w = 0; w < blocks[b]; ++w) {
                    if (row[w] & db[w]) { has = true; break; }
                }
                if (!has) {
                    da[wi] &= ~(1ULL << t);
                    changed = true;
                }
            }
        }
        if (changed) {
            if (isEmptyVec(da)) return false;
            for (int c = 0; c < K; ++c) {
                if (c == a) continue;
                if (!compat[c * K + a].empty() && !inq[c][a]) {
                    inq[c][a] = true;
                    q.push_back({c, a});
                }
            }
        }
    }
    for (int a = 0; a < K; ++a) if (isEmptyVec(dom[a])) return false;
    return true;
}

static bool dfs(vector<vector<ull>>& dom) {
    if (++nodesUsed > nodeBudget) return false;
    if (!propagate(dom)) return false;
    int var = -1, bestCnt = INT_MAX;
    for (int a = 0; a < K; ++a) {
        int cnt = bitCountVec(dom[a]);
        if (cnt == 0) return false;
        if (cnt > 1 && cnt < bestCnt) {
            bestCnt = cnt;
            var = a;
        }
    }
    if (var == -1) {
        answerLocal.assign(K, -1);
        for (int a = 0; a < K; ++a) {
            for (int wi = 0; wi < blocks[a]; ++wi) {
                if (dom[a][wi]) {
                    int t = __builtin_ctzll(dom[a][wi]);
                    answerLocal[a] = (wi << 6) + t;
                    break;
                }
            }
        }
        return true;
    }
    int cntVar = (int)cells[var].size();
    vector<pair<long long,int>> cand;
    for (int wi = 0; wi < blocks[var]; ++wi) {
        ull bits = dom[var][wi];
        while (bits) {
            int t = __builtin_ctzll(bits);
            bits &= bits - 1;
            int ia = (wi << 6) + t;
            if (ia >= cntVar) continue;
            cand.push_back({candScore[var][ia], ia});
        }
    }
    sort(cand.begin(), cand.end());
    for (auto& pr : cand) {
        int idx = pr.second;
        vector<vector<ull>> nd = dom;
        for (int w = 0; w < blocks[var]; ++w) nd[var][w] = 0;
        nd[var][idx >> 6] = 1ULL << (idx & 63);
        if (dfs(nd)) return true;
    }
    return false;
}

static bool verifySolution(const vector<string>& grid, const vector<char>& letters) {
    vector<int> gx(K), gy(K);
    bool used[32][32];
    memset(used, 0, sizeof(used));
    for (int l = 0; l < K; ++l) {
        int idx = answerLocal[l];
        if (idx < 0 || idx >= (int)cells[l].size()) return false;
        int pid = cells[l][idx];
        int x = pid % W, y = pid / W;
        if (used[y][x]) return false;
        used[y][x] = true;
        gx[l] = x; gy[l] = y;
    }
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int bestL = -1, bestD = INT_MAX;
            for (int l = 0; l < K; ++l) {
                int d = abs(x - gx[l]) + abs(y - gy[l]);
                if (d < bestD) { bestD = d; bestL = l; }
            }
            if (bestL < 0 || letters[bestL] != grid[y][x]) return false;
        }
    }
    return true;
}

static void buildCompat(bool allPairs) {
    compat.assign(K * K, {});
    vector<ull> masks, valid;
    static const int dx[4] = {1,-1,0,0};
    static const int dy[4] = {0,0,1,-1};
    for (int a = 0; a < K; ++a) {
        for (int b = a + 1; b < K; ++b) {
            if (!allPairs && !adjMat[a][b]) continue;
            int na = (int)cells[a].size();
            int nb = (int)cells[b].size();
            int aB = blocks[a], bB = blocks[b];
            compat[a * K + b].assign((size_t)na * bB, 0);
            compat[b * K + a].assign((size_t)nb * aB, 0);
            const auto& ca = cells[a];
            const auto& cb = cells[b];
            vector<int> useA, useB;
            if (allPairs) {
                useA = ca; useB = cb;
            } else {
                useA.reserve(ca.size()); useB.reserve(cb.size());
                for (int p : ca) {
                    int x = pxOf[p], y = pyOf[p];
                    bool touch = false;
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                        if (pixLabel[ny * W + nx] == b) { touch = true; break; }
                    }
                    if (touch) useA.push_back(p);
                }
                for (int p : cb) {
                    int x = pxOf[p], y = pyOf[p];
                    bool touch = false;
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                        if (pixLabel[ny * W + nx] == a) { touch = true; break; }
                    }
                    if (touch) useB.push_back(p);
                }
            }
            int mA = (int)useA.size(), mB = (int)useB.size();
            int M = mA + mB;
            masks.assign((size_t)M * 64 * bB, 0);
            valid.assign(bB, 0);
            for (int pi = 0; pi < M; ++pi) {
                int p = (pi < mA ? useA[pi] : useB[pi - mA]);
                int px = pxOf[p], py = pyOf[p];
                ull* base = masks.data() + (size_t)pi * 64 * bB;
                for (int ib = 0; ib < nb; ++ib) {
                    int q = cb[ib];
                    int d = abs(pxOf[q] - px) + abs(pyOf[q] - py);
                    base[(size_t)(d + 1) * bB + (ib >> 6)] |= 1ULL << (ib & 63);
                }
                for (int t = 1; t < 64; ++t) {
                    ull* cur = base + (size_t)t * bB;
                    ull* prev = base + (size_t)(t - 1) * bB;
                    for (int w = 0; w < bB; ++w) cur[w] |= prev[w];
                }
            }
            ull lastMask = (nb % 64 == 0) ? ~0ULL : ((1ULL << (nb % 64)) - 1);
            for (int ia = 0; ia < na; ++ia) {
                int qa = ca[ia];
                for (int w = 0; w < bB; ++w) valid[w] = ~0ULL;
                valid[bB - 1] &= lastMask;
                int qx = pxOf[qa], qy = pyOf[qa];
                for (int pi = 0; pi < mA; ++pi) {
                    int p = useA[pi];
                    int t = abs(pxOf[p] - qx) + abs(pyOf[p] - qy);
                    const ull* lt = masks.data() + ((size_t)pi * 64 + t) * bB;
                    for (int w = 0; w < bB; ++w) valid[w] &= ~lt[w];
                    bool any = false;
                    for (int w = 0; w < bB; ++w) if (valid[w]) { any = true; break; }
                    if (!any) break;
                }
                for (int pi = 0; pi < mB; ++pi) {
                    bool any = false;
                    for (int w = 0; w < bB; ++w) if (valid[w]) { any = true; break; }
                    if (!any) break;
                    int p = useB[pi];
                    int t = abs(pxOf[p] - qx) + abs(pyOf[p] - qy);
                    const ull* lt = masks.data() + ((size_t)(mA + pi) * 64 + t) * bB;
                    for (int w = 0; w < bB; ++w) valid[w] &= lt[w];
                }
                bool any = false;
                for (int w = 0; w < bB; ++w) if (valid[w]) { any = true; break; }
                if (any) {
                    ull* rowAB = compat[a * K + b].data() + (size_t)ia * bB;
                    for (int w = 0; w < bB; ++w) rowAB[w] = valid[w];
                    for (int w = 0; w < bB; ++w) {
                        ull bits = valid[w];
                        while (bits) {
                            int t = __builtin_ctzll(bits);
                            bits &= bits - 1;
                            int ib = (w << 6) + t;
                            compat[b * K + a][(size_t)ib * aB + (ia >> 6)] |= 1ULL << (ia & 63);
                        }
                    }
                }
            }
        }
    }
}

static bool solveOne(const vector<string>& grid, vector<char>& outLetters, vector<pair<int,int>>& outPos) {
    W = (int)grid[0].size();
    H = (int)grid.size();
    P = W * H;
    bool present[26] = {};
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x)
            present[grid[y][x] - 'a'] = true;
    vector<char> letters;
    int idxOf[26];
    memset(idxOf, -1, sizeof(idxOf));
    for (int c = 0; c < 26; ++c) if (present[c]) {
        idxOf[c] = (int)letters.size();
        letters.push_back((char)('a' + c));
    }
    K = (int)letters.size();
    cells.assign(K, {});
    pixLabel.resize(P);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            int l = idxOf[grid[y][x] - 'a'];
            cells[l].push_back(y * W + x);
            pixLabel[y * W + x] = l;
        }
    blocks.resize(K);
    for (int a = 0; a < K; ++a) blocks[a] = ((int)cells[a].size() + 63) / 64;

    memset(adjMat, 0, sizeof(adjMat));
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int la = idxOf[grid[y][x] - 'a'];
            if (x + 1 < W) {
                int lb = idxOf[grid[y][x + 1] - 'a'];
                if (la != lb) adjMat[la][lb] = adjMat[lb][la] = true;
            }
            if (y + 1 < H) {
                int lb = idxOf[grid[y + 1][x] - 'a'];
                if (la != lb) adjMat[la][lb] = adjMat[lb][la] = true;
            }
        }
    }

    pxOf.resize(P); pyOf.resize(P);
    for (int p = 0; p < P; ++p) { pxOf[p] = p % W; pyOf[p] = p / W; }

    candScore.assign(K, {});
    for (int a = 0; a < K; ++a) {
        int na = (int)cells[a].size();
        long long sx = 0, sy = 0;
        for (int p : cells[a]) { sx += p % W; sy += p / W; }
        candScore[a].resize(na);
        for (int i = 0; i < na; ++i) {
            int p = cells[a][i];
            long long dx = (long long)2 * (p % W) * na - 2 * sx;
            long long dy = (long long)2 * (p / W) * na - 2 * sy;
            candScore[a][i] = dx * dx + dy * dy;
        }
    }

    // Fast path: only constraints between side-adjacent regions. Usually
    // sufficient; verified before accepting, otherwise fall back to all pairs.
    buildCompat(false);
    vector<vector<ull>> dom(K);
    for (int a = 0; a < K; ++a) {
        dom[a].assign(blocks[a], ~0ULL);
        int rem = (int)cells[a].size() & 63;
        if (rem) dom[a].back() = (1ULL << rem) - 1;
    }
    nodesUsed = 0; nodeBudget = 200000;
    if (dfs(dom) && verifySolution(grid, letters)) {
        outLetters = letters;
        outPos.assign(K, {0, 0});
        for (int l = 0; l < K; ++l) {
            int pid = cells[l][answerLocal[l]];
            outPos[l] = {pid % W, pid / W};
        }
        return true;
    }

    // Exact fallback over all letter pairs.
    buildCompat(true);
    for (int a = 0; a < K; ++a) {
        dom[a].assign(blocks[a], ~0ULL);
        int rem = (int)cells[a].size() & 63;
        if (rem) dom[a].back() = (1ULL << rem) - 1;
    }
    nodesUsed = 0; nodeBudget = (1LL << 60);
    if (!dfs(dom)) return false;
    if (!verifySolution(grid, letters)) return false;
    outLetters = letters;
    outPos.assign(K, {0, 0});
    for (int l = 0; l < K; ++l) {
        int pid = cells[l][answerLocal[l]];
        outPos[l] = {pid % W, pid / W};
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int caseNo = 0;
    while (true) {
        int w, h;
        if (!(cin >> w >> h)) break;
        if (w == 0 && h == 0) break;
        vector<string> grid(h);
        for (int i = 0; i < h; ++i) cin >> grid[i];
        vector<char> letters;
        vector<pair<int,int>> pos;
        bool ok = solveOne(grid, letters, pos);
        caseNo++;
        cout << "Case " << caseNo << ":\n";
        if (ok) {
            for (int l = 0; l < (int)letters.size(); ++l)
                cout << letters[l] << ' ' << pos[l].first << ' ' << pos[l].second << '\n';
        }
        cout << '\n';
    }
    return 0;
}
