#include <bits/stdc++.h>
using namespace std;

// JOI 2017 Final T5 Rope.
// A pre-colored two-color sequence can be folded to length 2 iff every
// maximal same-color run except the first and last has even length, which
// is equivalent to: all run start positions share the same parity.
// For each candidate final color i, keep all its occurrences; the other
// final color is the mode among the remaining positions that satisfy the
// parity condition. Cost = N - kept_i - kept_other.

static int readInt() {
    int a = 0; char c = getchar();
    while (!isdigit(c)) c = getchar();
    while (isdigit(c)) { a = a * 10 + c - 48; c = getchar(); }
    return a;
}

const int MAXN = 1000007;
vector<vector<int>> pos;
int arr[MAXN], pot[MAXN], sz[MAXN];
int MX, N, M;

void delElem(int x) {
    if (--sz[pot[x]] == 0 && pot[x] == MX) --MX;
    ++sz[--pot[x]];
}

void addElem(int x) {
    --sz[pot[x]];
    ++sz[++pot[x]];
}

int main() {
    N = readInt(); M = readInt();
    pos.assign(M + 1, {});
    if (M == 1) { puts("0"); return 0; }
    for (int i = 1; i <= N; ++i) {
        arr[i] = readInt();
        ++pot[arr[i]];
        pos[arr[i]].push_back(i);
    }
    for (int i = 1; i <= M; ++i) {
        ++sz[pot[i]];
        MX = max(MX, pot[i]);
    }

    for (int i = 1; i <= M; ++i) {
        int ans = 1e9, p = 0, q, now, pre = MX;
        int S = (int)pos[i].size();
        --sz[pot[i]];
        while (!sz[MX]) --MX;
        now = MX;

        // Parity configuration 1: runs start on even positions, end on odd.
        while (p < S) {
            q = p;
            while (q < S && pos[i][q] - pos[i][p] == q - p) ++q;
            int st = pos[i][p], en = pos[i][q - 1];
            if (!(st & 1)) delElem(arr[st - 1]);
            if (en != N && (en & 1)) delElem(arr[en + 1]);
            p = q;
        }
        ans = min(ans, N - pot[i] - MX);
        MX = now;
        p = 0;

        // Undo configuration 1.
        while (p < S) {
            q = p;
            while (q < S && pos[i][q] - pos[i][p] == q - p) ++q;
            int st = pos[i][p], en = pos[i][q - 1];
            if (!(st & 1)) addElem(arr[st - 1]);
            if (en != N && (en & 1)) addElem(arr[en + 1]);
            p = q;
        }

        // Parity configuration 2: runs start on odd positions, end on even.
        p = 0;
        while (p < S) {
            q = p;
            while (q < S && pos[i][q] - pos[i][p] == q - p) ++q;
            int st = pos[i][p], en = pos[i][q - 1];
            if (st != 1 && (st & 1)) delElem(arr[st - 1]);
            if (en != N && !(en & 1)) delElem(arr[en + 1]);
            p = q;
        }
        ans = min(ans, N - pot[i] - MX);

        MX = pre;
        ++sz[pot[i]];
        p = 0;

        // Undo configuration 2.
        while (p < S) {
            q = p;
            while (q < S && pos[i][q] - pos[i][p] == q - p) ++q;
            int st = pos[i][p], en = pos[i][q - 1];
            if (st != 1 && (st & 1)) addElem(arr[st - 1]);
            if (en != N && !(en & 1)) addElem(arr[en + 1]);
            p = q;
        }

        printf("%d\n", ans);
    }
    return 0;
}
