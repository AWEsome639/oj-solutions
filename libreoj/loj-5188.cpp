#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long invfact[6];

long long C(long long x, int r) {
    if (r < 0 || x < r) return 0;
    long long res = 1;
    for (int i = 0; i < r; i++) res = res * ((x - i) % MOD) % MOD;
    return res * invfact[r] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    invfact[0] = 1;
    long long fact = 1;
    for (int i = 1; i <= 4; i++) {
        fact = fact * i % MOD;
        invfact[i] = modpow(fact, MOD - 2);
    }

    int N = n * n;
    vector<signed char> depth(N, (signed char)-1);
    vector<int> que;
    que.reserve((size_t)N);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == '#') {
                int id = i * n + j;
                depth[id] = 0;
                que.push_back(id);
            }

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    long long F = 0;
    size_t head = 0;
    while (head < que.size()) {
        int id = que[head++];
        int d = depth[id];
        if (d >= k) continue;
        int r = id / n, c = id % n;
        for (int dir = 0; dir < 4; dir++) {
            int nr = r + dr[dir], nc = c + dc[dir];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
            int nid = nr * n + nc;
            if (depth[nid] != (signed char)-1) continue;
            if (g[nr][nc] != '.') continue;
            depth[nid] = (signed char)(d + 1);
            que.push_back(nid);
            if (d + 1 == 1) F++;
        }
    }
    vector<int>().swap(que);

    // degF[v] = number of 4-neighbours of v at BFS depth 1 (only depth-2 cells can have any).
    vector<unsigned char> degF(N, 0);
    long long cntK[5] = {0, 0, 0, 0, 0};
    for (int id = 0; id < N; id++) {
        if (depth[id] == 2) {
            int r = id / n, c = id % n;
            int a = 0;
            for (int dir = 0; dir < 4; dir++) {
                int nr = r + dr[dir], nc = c + dc[dir];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                if (depth[nr * n + nc] == 1) a++;
            }
            degF[id] = (unsigned char)a;
            cntK[a]++;
        }
    }

    long long ans = C(F, k); // b = 0 : choose all k cells from F

    if (k >= 2) {
        // b = 1, f = k-1
        int f = k - 1;
        long long s = 0;
        for (int id = 0; id < N; id++) {
            if (depth[id] >= 2) {
                int a = degF[id];
                long long term = C(F, f) - C(F - a, f);
                if (term < 0) term += MOD;
                s += term;
            }
        }
        ans = (ans + s) % MOD;
    }

    long long kkEdgeSubtract = 0;
    long long totalPairsK = 0;
    long long g2_vals[12];
    if (k == 4) {
        for (int x = 0; x < 12; x++) g2_vals[x] = C(F - x, 2);
    }
    long long C_F_2 = C(F, 2);

    if (k >= 3) {
        int f = k - 2;
        long long adjSum = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int id = i * n + j;
                if (depth[id] < 2) continue;
                // right and down edges only
                if (j + 1 < n) {
                    int nid = id + 1;
                    if (depth[nid] >= 2) {
                        int d = (int)degF[id] + (int)degF[nid];
                        long long term = C(F, f) - C(F - d, f);
                        if (term < 0) term += MOD;
                        adjSum += term;
                        if (k == 4 && depth[id] == 2 && depth[nid] == 2) {
                            long long h = C_F_2 - g2_vals[degF[id]] - g2_vals[degF[nid]] + g2_vals[degF[id] + degF[nid]];
                            h %= MOD;
                            if (h < 0) h += MOD;
                            kkEdgeSubtract += h;
                        }
                    }
                }
                if (i + 1 < n) {
                    int nid = id + n;
                    if (depth[nid] >= 2) {
                        int d = (int)degF[id] + (int)degF[nid];
                        long long term = C(F, f) - C(F - d, f);
                        if (term < 0) term += MOD;
                        adjSum += term;
                        if (k == 4 && depth[id] == 2 && depth[nid] == 2) {
                            long long h = C_F_2 - g2_vals[degF[id]] - g2_vals[degF[nid]] + g2_vals[degF[id] + degF[nid]];
                            h %= MOD;
                            if (h < 0) h += MOD;
                            kkEdgeSubtract += h;
                        }
                    }
                }
            }
        }
        adjSum %= MOD;
        kkEdgeSubtract %= MOD;
        ans = (ans + adjSum) % MOD;

        if (k == 3) {
            long long s2 = 0;
            for (int id = 0; id < N; id++) {
                if (depth[id] != 1) continue;
                int r = id / n, c = id % n;
                int dk = 0;
                for (int dir = 0; dir < 4; dir++) {
                    int nr = r + dr[dir], nc = c + dc[dir];
                    if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                    if (depth[nr * n + nc] == 2) dk++;
                }
                s2 += (long long)dk * (dk - 1) / 2;
            }
            ans = (ans + s2) % MOD;
        } else if (k == 4) {
            // all unordered pairs among K
            long long s = 0;
            for (int a = 1; a <= 4; a++) {
                for (int b = a; b <= 4; b++) {
                    long long pairs;
                    if (a == b) pairs = cntK[a] * (cntK[a] - 1) / 2;
                    else pairs = cntK[a] * cntK[b];
                    if (pairs == 0) continue;
                    long long h = C_F_2 - g2_vals[a] - g2_vals[b] + g2_vals[a + b];
                    h %= MOD;
                    if (h < 0) h += MOD;
                    s = (s + (pairs % MOD) * h) % MOD;
                }
            }
            totalPairsK = s;
        }
    }

    long long connTriples = 0;
    long long pairIso = 0, threeIso = 0, overlapCorr = 0;

    if (k == 3) {
        // already added s2 above
    }

    if (k == 4) {
        // overlap correction + pair_isolated + three_isolated via F cells
        for (int id = 0; id < N; id++) {
            if (depth[id] != 1) continue;
            int r = id / n, c = id % n;
            int A[4], Asz = 0;
            int Ar[4], Ac[4];
            for (int dir = 0; dir < 4; dir++) {
                int nr = r + dr[dir], nc = c + dc[dir];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                int nid = nr * n + nc;
                if (depth[nid] == 2) {
                    A[Asz] = nid;
                    Ar[Asz] = nr;
                    Ac[Asz] = nc;
                    Asz++;
                }
            }
            if (Asz >= 3) threeIso += (long long)Asz * (Asz - 1) * (Asz - 2) / 6;
            if (Asz >= 2) {
                for (int x = 0; x < Asz; x++) {
                    for (int y = x + 1; y < Asz; y++) {
                        int u = A[x], v = A[y];
                        int d1x = Ar[x] - r, d1y = Ac[x] - c;
                        int d2x = Ar[y] - r, d2y = Ac[y] - c;
                        int inter;
                        if (d1x == -d2x && d1y == -d2y) {
                            inter = 1;
                            // unique common neighbour is w itself, always canonical
                        } else {
                            int wr = r + d1x + d2x, wc = c + d1y + d2y;
                            int wid = wr * n + wc;
                            if (depth[wid] == 1) {
                                inter = 2;
                                if (wid < id) continue; // count once, at the smaller common F id
                            } else {
                                inter = 1;
                            }
                        }
                        int a = degF[u], b = degF[v];
                        long long delta = g2_vals[a + b - inter] - g2_vals[a + b];
                        delta %= MOD;
                        if (delta < 0) delta += MOD;
                        overlapCorr += delta;
                    }
                }
            }
            // pair + isolated
            if (Asz >= 2) {
                for (int x = 0; x < Asz; x++) {
                    int ar = Ar[x], ac = Ac[x];
                    for (int dir = 0; dir < 4; dir++) {
                        int br = ar + dr[dir], bc = ac + dc[dir];
                        if (br < 0 || br >= n || bc < 0 || bc >= n) continue;
                        int bid = br * n + bc;
                        if (depth[bid] < 2) continue;
                        int cnt = Asz - 1;
                        for (int y = 0; y < Asz; y++) {
                            if (y == x) continue;
                            if (abs(br - Ar[y]) + abs(bc - Ac[y]) == 1) cnt--;
                        }
                        pairIso += cnt;
                    }
                }
            }
        }

        // connected triples in B: straight horizontal / vertical, and L shapes
        // Straight
        for (int i = 0; i < n; i++) {
            int base = i * n;
            for (int j = 0; j + 2 < n; j++) {
                int id1 = base + j, id2 = id1 + 1, id3 = id1 + 2;
                if (depth[id1] >= 2 && depth[id2] >= 2 && depth[id3] >= 2)
                    connTriples += (long long)degF[id1] + degF[id2] + degF[id3];
            }
        }
        for (int i = 0; i + 2 < n; i++) {
            for (int j = 0; j < n; j++) {
                int id1 = i * n + j, id2 = id1 + n, id3 = id2 + n;
                if (depth[id1] >= 2 && depth[id2] >= 2 && depth[id3] >= 2)
                    connTriples += (long long)degF[id1] + degF[id2] + degF[id3];
            }
        }
        // L shapes
        for (int i = 0; i + 1 < n; i++) {
            for (int j = 0; j + 1 < n; j++) {
                int ida = i * n + j;
                int idb = ida + 1;
                int idc = ida + n;
                int idd = idc + 1;
                signed char da = depth[ida], db = depth[idb], dc = depth[idc], dd = depth[idd];
                // missing a -> {b,c,d}
                if (db >= 2 && dc >= 2 && dd >= 2) {
                    connTriples += (long long)degF[idb] + degF[idc] + degF[idd] - (da == 1 ? 1 : 0);
                }
                // missing b -> {a,c,d}
                if (da >= 2 && dc >= 2 && dd >= 2) {
                    connTriples += (long long)degF[ida] + degF[idc] + degF[idd] - (db == 1 ? 1 : 0);
                }
                // missing c -> {a,b,d}
                if (da >= 2 && db >= 2 && dd >= 2) {
                    connTriples += (long long)degF[ida] + degF[idb] + degF[idd] - (dc == 1 ? 1 : 0);
                }
                // missing d -> {a,b,c}
                if (da >= 2 && db >= 2 && dc >= 2) {
                    connTriples += (long long)degF[ida] + degF[idb] + degF[idc] - (dd == 1 ? 1 : 0);
                }
            }
        }
        long long cTri = connTriples % MOD;
        long long add = cTri + (pairIso % MOD) + (threeIso % MOD);
        add %= MOD;
        ans = (ans + add) % MOD;

        long long nonadj = (totalPairsK - kkEdgeSubtract + overlapCorr) % MOD;
        if (nonadj < 0) nonadj += MOD;
        ans = (ans + nonadj) % MOD;
    }

    ans %= MOD;
    if (ans < 0) ans += MOD;
    cout << ans << "\n";
    return 0;
}
