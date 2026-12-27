#include <bits/stdc++.h>
using namespace std;

static const int MAXC = 1024;
static const int MAXR = 4096;
static const int MAXNODE = 20000;

int Lch[MAXNODE], Rch[MAXNODE], Uc[MAXNODE], Dn[MAXNODE];
int Cc[MAXNODE], rowId[MAXNODE];
int Scol[MAXC + 5];
int rowR[MAXR + 5], rowC[MAXR + 5], rowD[MAXR + 5];
int ansRow[300], ansCnt;
int tot;

void initDLX(int n) {
    for (int i = 0; i <= n; ++i) {
        Lch[i] = i - 1;
        Rch[i] = i + 1;
        Uc[i] = Dn[i] = i;
        Cc[i] = i;
        Scol[i] = 0;
    }
    Lch[0] = n;
    Rch[n] = 0;
    tot = n;
}

void addRow(int rid, const int cols[4]) {
    int first = -1;
    for (int k = 0; k < 4; ++k) {
        int c = cols[k];
        ++tot;
        rowId[tot] = rid;
        Cc[tot] = c;
        Scol[c]++;
        Uc[tot] = Uc[c];
        Dn[tot] = c;
        Dn[Uc[c]] = tot;
        Uc[c] = tot;
        if (first == -1) first = tot;
        else {
            Lch[tot] = tot - 1;
            Rch[tot - 1] = tot;
        }
    }
    Lch[first] = tot;
    Rch[tot] = first;
}

void cover(int c) {
    Rch[Lch[c]] = Rch[c];
    Lch[Rch[c]] = Lch[c];
    for (int i = Dn[c]; i != c; i = Dn[i]) {
        for (int j = Rch[i]; j != i; j = Rch[j]) {
            Uc[Dn[j]] = Uc[j];
            Dn[Uc[j]] = Dn[j];
            --Scol[Cc[j]];
        }
    }
}

void uncover(int c) {
    for (int i = Uc[c]; i != c; i = Uc[i]) {
        for (int j = Lch[i]; j != i; j = Lch[j]) {
            ++Scol[Cc[j]];
            Dn[Uc[j]] = j;
            Uc[Dn[j]] = j;
        }
    }
    Rch[Lch[c]] = c;
    Lch[Rch[c]] = c;
}

bool search(int depth) {
    if (Rch[0] == 0) {
        ansCnt = depth;
        return true;
    }
    int c = -1;
    for (int i = Rch[0]; i != 0; i = Rch[i]) {
        if (c == -1 || Scol[i] < Scol[c]) c = i;
    }
    if (c == -1 || Scol[c] == 0) return false;
    cover(c);
    for (int i = Dn[c]; i != c; i = Dn[i]) {
        ansRow[depth] = rowId[i];
        for (int j = Rch[i]; j != i; j = Rch[j]) cover(Cc[j]);
        if (search(depth + 1)) return true;
        for (int j = Lch[i]; j != i; j = Lch[j]) uncover(Cc[j]);
    }
    uncover(c);
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    if (!(cin >> K)) return 0;
    for (int ds = 0; ds < K; ++ds) {
        vector<string> g(16);
        for (int i = 0; i < 16; ++i) cin >> g[i];
        initDLX(MAXC);
        int rid = 0;
        for (int r = 0; r < 16; ++r) {
            for (int c = 0; c < 16; ++c) {
                int blk = (r / 4) * 4 + (c / 4);
                int fixed = -1;
                if (g[r][c] >= 'A' && g[r][c] <= 'P') fixed = g[r][c] - 'A';
                for (int d = 0; d < 16; ++d) {
                    if (fixed != -1 && d != fixed) continue;
                    int cols[4];
                    cols[0] = (r * 16 + c) + 1;
                    cols[1] = 256 + (r * 16 + d) + 1;
                    cols[2] = 512 + (c * 16 + d) + 1;
                    cols[3] = 768 + (blk * 16 + d) + 1;
                    ++rid;
                    rowR[rid] = r; rowC[rid] = c; rowD[rid] = d;
                    addRow(rid, cols);
                }
            }
        }
        ansCnt = 0;
        search(0);
        vector<string> out = g;
        for (int i = 0; i < ansCnt; ++i) {
            int id = ansRow[i];
            out[rowR[id]][rowC[id]] = char('A' + rowD[id]);
        }
        if (ds > 0) cout << "\n";
        for (int i = 0; i < 16; ++i) cout << out[i] << "\n";
    }
    return 0;
}
