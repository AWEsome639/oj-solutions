// UOJ #39 【清华集训2014】简单回路
// 标准 IO，需 main。插头 DP（轮廓线括号序列，禁止成环）+ 上下双向拼接。
// n<=1000, m<=6, Q<=10000, mod 1000000007
#include <cstdio>
#include <cstring>
#include <vector>
#include <cstdint>
#include <string>

using namespace std;

static const int MOD = 1000000007;
static const int MAXX = 1 << 16;   // m<=7 时 4^(m+1)<=65536

static int n, m, k;
static unsigned char grid[1005][10];

static int dp[MAXX], nd[MAXX];
static int stamp[MAXX], curStamp = 0;
static vector<int> act, nact;

// ---- bracket helpers (slot p, digit 0/1/2) ----
static inline int dig(int s, int p) { return (s >> (2 * p)) & 3; }
static inline int setDigit(int s, int p, int d) {
    return (s & ~(3 << (2 * p))) | (d << (2 * p));
}
// partner of '(' at slot p, scanning right
static int findRight(int s, int p) {
    int cnt = 0;
    for (int q = p + 1; q <= 8; q++) {
        int d = dig(s, q);
        if (d == 1) cnt++;
        else if (d == 2) { if (cnt == 0) return q; cnt--; }
    }
    return -1;
}
// partner of ')' at slot p, scanning left
static int findLeft(int s, int p) {
    int cnt = 0;
    for (int q = p - 1; q >= 0; q--) {
        int d = dig(s, q);
        if (d == 2) cnt++;
        else if (d == 1) { if (cnt == 0) return q; cnt--; }
    }
    return -1;
}

static inline void addTo(int s, int v) {
    if (stamp[s] != curStamp) { stamp[s] = curStamp; nd[s] = v; nact.push_back(s); }
    else { int t = nd[s] + v; if (t >= MOD) t -= MOD; nd[s] = t; }
}

// res[r] = states (value,count) at start of row r+1, i.e. on boundary r
// encoding: slot 0 == 0; slot c+1 == plug on edge (r,c)-(r+1,c), 1-based column c+1
static void runDP(int nn, int mm, vector<vector<pair<int, int> > > &res) {
    res.assign(nn + 1, vector<pair<int, int> >());
    act.clear(); nact.clear();
    curStamp++;
    dp[0] = 1; act.push_back(0);
    res[0].push_back(make_pair(0, 1));
    for (int i = 1; i <= nn; i++) {
        for (int j = 0; j < mm; j++) {
            curStamp++;
            nact.clear();
            const bool blocked = grid[i][j] != 0;
            for (size_t t = 0; t < act.size(); t++) {
                int s = act[t];
                int v = dp[s];
                if (!v) continue;
                int left = dig(s, j);
                int up = dig(s, j + 1);
                int base = s & ~((3 << (2 * j)) | (3 << (2 * (j + 1))));
                if (blocked) {
                    if (left == 0 && up == 0) addTo(s, v);
                    continue;
                }
                if (left == 0 && up == 0) {
                    addTo(s, v);                                    // cell unused
                    if (j + 1 < mm && i + 1 <= nn)                  // start a turn: down='(', right=')'
                        addTo(base | (1 << (2 * j)) | (2 << (2 * (j + 1))), v);
                } else if (left != 0 && up == 0) {
                    if (i + 1 <= nn) addTo(s, v);                   // left -> down (state unchanged)
                    if (j + 1 < mm) addTo(base | (left << (2 * (j + 1))), v); // left -> right
                } else if (left == 0 && up != 0) {
                    if (i + 1 <= nn) addTo(base | (up << (2 * j)), v);        // up -> down
                    if (j + 1 < mm) addTo(s, v);                    // up -> right (state unchanged)
                } else {
                    if (left == 1 && up == 2) {
                        // a cycle closes here -> forbidden in forward/backward part
                    } else if (left == 1 && up == 1) {
                        int p = findRight(s, j + 1);
                        if (p >= 0) addTo(setDigit(base, p, 1), v);
                    } else if (left == 2 && up == 2) {
                        int p = findLeft(s, j);
                        if (p >= 0) addTo(setDigit(base, p, 2), v);
                    } else {                                        // left==2 && up==1
                        addTo(base, v);
                    }
                }
            }
            for (size_t t = 0; t < act.size(); t++) dp[act[t]] = 0;
            act.clear();
            for (size_t t = 0; t < nact.size(); t++) {
                int s = nact[t];
                dp[s] = nd[s]; nd[s] = 0; act.push_back(s);
            }
            nact.clear();
        }
        // end of row i: right plug must be absent, then shift down plugs into up slots
        res[i].clear();
        for (size_t t = 0; t < act.size(); t++) {
            int s = act[t];
            if (dig(s, mm) != 0) continue;
            res[i].push_back(make_pair(s << 2, dp[s]));
        }
        for (size_t t = 0; t < act.size(); t++) dp[act[t]] = 0;
        act.clear();
        for (size_t t = 0; t < res[i].size(); t++) {
            dp[res[i][t].first] = res[i][t].second;
            act.push_back(res[i][t].first);
        }
    }
}

static inline int supportMask(int s, int mm) {
    int mk = 0;
    for (int c = 0; c < mm; c++) if (dig(s, c + 1) != 0) mk |= 1 << c;
    return mk;
}

// are the two non-crossing matchings, joined at the boundary, one single cycle?
static bool singleCycle(int s1, int s2, int mm) {
    int p1[10], p2[10], st[10];
    for (int i = 0; i < 10; i++) { p1[i] = -1; p2[i] = -1; }
    int top = 0;
    for (int p = 0; p <= mm; p++) {
        int d = dig(s1, p);
        if (d == 1) st[top++] = p;
        else if (d == 2) { int q = st[--top]; p1[q] = p; p1[p] = q; }
    }
    top = 0;
    for (int p = 0; p <= mm; p++) {
        int d = dig(s2, p);
        if (d == 1) st[top++] = p;
        else if (d == 2) { int q = st[--top]; p2[q] = p; p2[p] = q; }
    }
    int cols[10], nc = 0;
    for (int c = 1; c <= mm; c++) if (dig(s1, c) != 0) cols[nc++] = c;
    if (nc == 0) return false;
    int start = cols[0];
    int cur = start, cnt = 0;
    do {
        cur = p1[cur];
        if (cur < 0) return false;
        cur = p2[cur];
        if (cur < 0) return false;
        cnt++;
        if (cnt > nc) return false;
    } while (cur != start);
    return cnt == nc / 2;
}

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    memset(grid, 0, sizeof(grid));
    for (int t = 0; t < k; t++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) break;
        if (x >= 1 && x <= n && y >= 1 && y <= m) grid[x][y - 1] = 1;
    }
    int Q = 0;
    if (scanf("%d", &Q) != 1) Q = 0;
    vector<int> qx(Q), qy(Q);
    for (int t = 0; t < Q; t++) {
        if (scanf("%d %d", &qx[t], &qy[t]) != 2) { qx[t] = 0; qy[t] = 0; }
    }

    // no possible query edge at all
    if (n <= 1 || m <= 1 || m > 7) {
        for (int t = 0; t < Q; t++) printf("0\n");
        return 0;
    }

    vector<vector<pair<int, int> > > F, R;
    runDP(n, m, F);

    // vertical reflection: row i of reflected grid == row n+1-i of original
    static unsigned char refl[1005][10];
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < m; j++) refl[i][j] = grid[n + 1 - i][j];
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < m; j++) grid[i][j] = refl[i][j];
    runDP(n, m, R);

    vector<char> need(n + 1, 0);
    for (int t = 0; t < Q; t++)
        if (qx[t] >= 1 && qx[t] <= n - 1 && qy[t] >= 1 && qy[t] <= m) need[qx[t]] = 1;

    vector<vector<int> > ansx(n + 1);
    for (int x = 1; x <= n - 1; x++) {
        if (!need[x]) continue;
        ansx[x].assign(m, 0);
        vector<pair<int, int> > &A = F[x];      // pieces in rows 1..x
        vector<pair<int, int> > &B = R[n - x];  // pieces in rows x+1..n
        for (size_t a = 0; a < A.size(); a++) {
            int s1 = A[a].first;
            int mk = supportMask(s1, m);
            if (mk == 0) continue;
            for (size_t b = 0; b < B.size(); b++) {
                int s2 = B[b].first;
                if (supportMask(s2, m) != mk) continue;
                if (!singleCycle(s1, s2, m)) continue;
                long long prod = (long long)A[a].second * B[b].second % MOD;
                for (int c = 0; c < m; c++) if (mk & (1 << c)) {
                    int t = (int)((ansx[x][c] + prod) % MOD);
                    ansx[x][c] = t;
                }
            }
        }
    }

    for (int t = 0; t < Q; t++) {
        int x = qx[t], y = qy[t];
        if (x >= 1 && x <= n - 1 && y >= 1 && y <= m) printf("%d\n", ansx[x][y - 1]);
        else printf("0\n");
    }
    return 0;
}
