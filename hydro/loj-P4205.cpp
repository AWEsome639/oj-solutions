#include <bits/stdc++.h>
using namespace std;

/* Board shape: 10 rows, row r (0-based) has r+1 cells, left aligned.
   Cell (r,c) neighbours: (r-1,c), (r+1,c), (r,c-1), (r,c+1).
   12 pieces = 1 triomino (A), 3 tetrominoes (B,C,D), 8 pentominoes (E..L).
   Every piece may be rotated by 90 degrees and mirrored. */

static const int N = 10;

int cid[N][N];              /* id of cell (r,c) */
int cellR[55], cellC[55];   /* coordinates of each id */
int ncells;

int szp[12];                            /* number of cells of each piece */
vector<vector<pair<int, int> > > oriList[12];  /* distinct orientations */

struct Placement {
    int piece;
    unsigned long long mask;            /* cells covered, bit per cell id */
};
vector<Placement> bucket[55];           /* placements grouped by smallest cell id */

int res[55];                 /* 0 = empty, otherwise piece index + 1 */
bool used[12];
unsigned long long occMask;  /* occupied cells */
int emptyLeft;

/* Build the 8 transformations of a piece and keep the distinct ones. */
static void addOrient(int p, const vector<pair<int, int> > &base) {
    set<vector<pair<int, int> > > seen;
    for (int k = 0; k < 8; k++) {
        vector<pair<int, int> > v;
        for (size_t i = 0; i < base.size(); i++) {
            int x = base[i].first, y = base[i].second;
            int nx = 0, ny = 0;
            if (k == 0) { nx = x;  ny = y;  }
            else if (k == 1) { nx = -y; ny = x;  }
            else if (k == 2) { nx = -x; ny = -y; }
            else if (k == 3) { nx = y;  ny = -x; }
            else if (k == 4) { nx = x;  ny = -y; }
            else if (k == 5) { nx = y;  ny = x;  }
            else if (k == 6) { nx = -x; ny = y;  }
            else { nx = -y; ny = -x; }
            v.push_back(make_pair(nx, ny));
        }
        int mnr = INT_MAX, mnc = INT_MAX;
        for (size_t i = 0; i < v.size(); i++) {
            mnr = min(mnr, v[i].first);
            mnc = min(mnc, v[i].second);
        }
        for (size_t i = 0; i < v.size(); i++) {
            v[i].first -= mnr;
            v[i].second -= mnc;
        }
        sort(v.begin(), v.end());
        if (seen.insert(v).second) oriList[p].push_back(v);
    }
    szp[p] = (int)base.size();
}

/* Safe pruning: every connected empty region must have a size that can be
   written as a sum of sizes of the still unused pieces. */
static bool feasible() {
    bool reach[56];
    memset(reach, 0, sizeof(reach));
    reach[0] = true;
    for (int p = 0; p < 12; p++) {
        if (used[p]) continue;
        int s = szp[p];
        for (int j = 55; j >= s; j--)
            if (reach[j - s]) reach[j] = true;
    }
    bool vis[55];
    memset(vis, 0, sizeof(vis));
    int stk[55];
    for (int i = 0; i < ncells; i++) {
        if (res[i] != 0 || vis[i]) continue;
        int top = 0, cnt = 0;
        stk[top++] = i;
        vis[i] = true;
        while (top > 0) {
            int u = stk[--top];
            cnt++;
            int r = cellR[u], c = cellC[u];
            int dr[4] = {-1, 1, 0, 0};
            int dc[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4; d++) {
                int a = r + dr[d], b = c + dc[d];
                if (a < 0 || a >= N || b < 0 || b > a) continue;
                int v = cid[a][b];
                if (res[v] == 0 && !vis[v]) { vis[v] = true; stk[top++] = v; }
            }
        }
        if (!reach[cnt]) return false;
    }
    return true;
}

static bool dfs(int left) {
    if (left == 0) return true;
    int e = -1;
    for (int i = 0; i < ncells; i++) if (res[i] == 0) { e = i; break; }
    if (e < 0) return false;
    /* The piece covering e can only be one of the placements listed in
       bucket[e], because all cells with smaller id are already filled. */
    for (size_t k = 0; k < bucket[e].size(); k++) {
        int p = bucket[e][k].piece;
        if (used[p]) continue;
        unsigned long long m = bucket[e][k].mask;
        if (m & occMask) continue;
        used[p] = true;
        occMask |= m;
        for (int i = 0; i < ncells; i++) if ((m >> i) & 1ULL) res[i] = p + 1;
        int nl = left - szp[p];
        if (feasible() && dfs(nl)) return true;
        for (int i = 0; i < ncells; i++) if ((m >> i) & 1ULL) res[i] = 0;
        occMask &= ~m;
        used[p] = false;
    }
    return false;
}

static bool cmpPlace(const Placement &a, const Placement &b) {
    return szp[a.piece] > szp[b.piece];
}

int main() {
    ncells = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c <= r; c++) {
            cid[r][c] = ncells;
            cellR[ncells] = r;
            cellC[ncells] = c;
            ncells++;
        }
    }

    /* Cell lists of the twelve pieces, A..L. */
    vector<vector<pair<int, int> > > shapes(12);

    shapes[0].push_back(make_pair(0, 1));   /* A: 3 cells */
    shapes[0].push_back(make_pair(1, 0));
    shapes[0].push_back(make_pair(1, 1));

    shapes[1].push_back(make_pair(0, 0));   /* B: 4 cells, straight */
    shapes[1].push_back(make_pair(1, 0));
    shapes[1].push_back(make_pair(2, 0));
    shapes[1].push_back(make_pair(3, 0));

    shapes[2].push_back(make_pair(0, 2));   /* C: 4 cells, L shape */
    shapes[2].push_back(make_pair(1, 0));
    shapes[2].push_back(make_pair(1, 1));
    shapes[2].push_back(make_pair(1, 2));

    shapes[3].push_back(make_pair(0, 0));   /* D: 4 cells, square */
    shapes[3].push_back(make_pair(0, 1));
    shapes[3].push_back(make_pair(1, 0));
    shapes[3].push_back(make_pair(1, 1));

    shapes[4].push_back(make_pair(0, 0));   /* E: V */
    shapes[4].push_back(make_pair(0, 1));
    shapes[4].push_back(make_pair(0, 2));
    shapes[4].push_back(make_pair(1, 0));
    shapes[4].push_back(make_pair(2, 0));

    shapes[5].push_back(make_pair(0, 2));   /* F: Y */
    shapes[5].push_back(make_pair(1, 0));
    shapes[5].push_back(make_pair(1, 1));
    shapes[5].push_back(make_pair(1, 2));
    shapes[5].push_back(make_pair(1, 3));

    shapes[6].push_back(make_pair(0, 0));   /* G: U */
    shapes[6].push_back(make_pair(0, 2));
    shapes[6].push_back(make_pair(1, 0));
    shapes[6].push_back(make_pair(1, 1));
    shapes[6].push_back(make_pair(1, 2));

    shapes[7].push_back(make_pair(0, 1));   /* H: P */
    shapes[7].push_back(make_pair(0, 2));
    shapes[7].push_back(make_pair(1, 0));
    shapes[7].push_back(make_pair(1, 1));
    shapes[7].push_back(make_pair(1, 2));

    shapes[8].push_back(make_pair(0, 1));   /* I: N */
    shapes[8].push_back(make_pair(1, 0));
    shapes[8].push_back(make_pair(1, 1));
    shapes[8].push_back(make_pair(2, 0));
    shapes[8].push_back(make_pair(3, 0));

    shapes[9].push_back(make_pair(0, 1));   /* J: T */
    shapes[9].push_back(make_pair(1, 0));
    shapes[9].push_back(make_pair(1, 1));
    shapes[9].push_back(make_pair(1, 2));
    shapes[9].push_back(make_pair(2, 1));

    shapes[10].push_back(make_pair(0, 0));  /* K: W */
    shapes[10].push_back(make_pair(1, 0));
    shapes[10].push_back(make_pair(1, 1));
    shapes[10].push_back(make_pair(2, 1));
    shapes[10].push_back(make_pair(2, 2));

    shapes[11].push_back(make_pair(0, 0));  /* L: long L */
    shapes[11].push_back(make_pair(1, 0));
    shapes[11].push_back(make_pair(1, 1));
    shapes[11].push_back(make_pair(1, 2));
    shapes[11].push_back(make_pair(1, 3));

    for (int p = 0; p < 12; p++) addOrient(p, shapes[p]);

    /* Read the whole file and keep only board characters. */
    string s, all;
    while (cin >> s) all += s;
    string cells;
    for (size_t i = 0; i < all.size(); i++) {
        char ch = all[i];
        if (ch == '.' || (ch >= 'A' && ch <= 'L')) cells += ch;
    }

    memset(res, 0, sizeof(res));
    memset(used, 0, sizeof(used));
    occMask = 0;
    emptyLeft = 0;
    int idx = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c <= r; c++) {
            char ch = '.';
            if (idx < (int)cells.size()) ch = cells[idx];
            idx++;
            int id = cid[r][c];
            if (ch == '.') {
                res[id] = 0;
                emptyLeft++;
            } else {
                int p = ch - 'A';
                res[id] = p + 1;
                used[p] = true;
                occMask |= (1ULL << id);
            }
        }
    }

    /* Enumerate every legal placement of every piece in every orientation. */
    for (int p = 0; p < 12; p++) {
        for (size_t o = 0; o < oriList[p].size(); o++) {
            const vector<pair<int, int> > &v = oriList[p][o];
            int h = 0, w = 0;
            for (size_t i = 0; i < v.size(); i++) {
                h = max(h, v[i].first + 1);
                w = max(w, v[i].second + 1);
            }
            for (int dr = 0; dr + h <= N; dr++) {
                for (int dc = 0; dc + w <= N; dc++) {
                    unsigned long long m = 0;
                    int mn = 100;
                    bool ok = true;
                    for (size_t i = 0; i < v.size(); i++) {
                        int r = dr + v[i].first;
                        int c = dc + v[i].second;
                        if (c > r) { ok = false; break; }   /* outside triangle */
                        int id = cid[r][c];
                        m |= (1ULL << id);
                        if (id < mn) mn = id;
                    }
                    if (!ok) continue;
                    Placement pl;
                    pl.piece = p;
                    pl.mask = m;
                    bucket[mn].push_back(pl);
                }
            }
        }
    }
    for (int i = 0; i < ncells; i++)
        if (bucket[i].size() > 1) sort(bucket[i].begin(), bucket[i].end(), cmpPlace);

    bool solved = false;
    if (emptyLeft == 0) solved = true;
    else if (feasible() && dfs(emptyLeft)) solved = true;

    if (!solved) {
        printf("No solution\n");
    } else {
        for (int r = 0; r < N; r++) {
            for (int c = 0; c <= r; c++) putchar((char)('A' + res[cid[r][c]] - 1));
            putchar('\n');
        }
    }
    return 0;
}
