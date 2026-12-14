// Railway Trip 2 -- JOI 2022 Final, Task 4 (LOJ #3665)
//
// MODEL
// -----
// Stations 1..N stand on a line.  Line j starts at A_j, ends at B_j and stops
// at every station in between.  The rider may BOARD line j only at one of the
// first K stops counted from A_j, i.e. at
//     x in [A_j, min(A_j + K - 1, B_j - 1)]        when A_j < B_j,
//     x in [max(A_j - K + 1, B_j + 1), A_j]        when A_j > B_j,
// and may ALIGHT at any later station of that line (up to the terminal one).
//
// Hence, with ONE ride starting at station x the rider can move
//     right  up to  R1[x] = max{ B_j : A_j < B_j, A_j <= x <= A_j + K - 1 },
//     left   down to L1[x] = min{ B_j : A_j > B_j, A_j - K + 1 <= x <= A_j },
// where a route whose terminal station is on the wrong side of x simply
// cannot carry x forward/backward (B_j > x or B_j < x), and "not moving" is
// always allowed.  So the set of stations reachable in ONE ride from x is
// exactly the interval [L1[x], R1[x]].
//
// STRUCTURE
// ---------
// Let S_t be the set of stations reachable with AT MOST t rides (S_0 = {S}).
// If S_t = [l, r] then
//     S_{t+1} = union over z in [l, r] of [L1[z], R1[z]].
// Every interval of that union owns its centre z, and the centres z fill
// [l, r] completely, so no gap can appear: S_{t+1} is again an interval,
//     S_{t+1} = [ min_{z in [l,r]} L1[z] , max_{z in [l,r]} R1[z] ].
// In particular S_t is nested increasing in t.
//
// DOUBLING
// --------
// For a single start x let (Ls[k][x], Rs[k][x]) be the interval reachable
// with 2^k rides.  Then
//     Ls[0] = L1,  Rs[0] = R1,
//     Ls[k][x] = min_{z in [Ls[k-1][x], Rs[k-1][x]]} Ls[k-1][z],
//     Rs[k][x] = max_{z in [Ls[k-1][x], Rs[k-1][x]]} Rs[k-1][z],
// both range queries answered in O(1) by a sparse table of the level below.
// For an arbitrary interval [l, r] the same 2^k-ride expansion is
//     [ min_{z in [l,r]} Ls[k][z] , max_{z in [l,r]} Rs[k][z] ].
//
// QUERY
// -----
// T is reachable within t rides iff T lies in S_t.  Since S_t grows, the
// predicate "T not in S_t" is downward closed in t, so binary lifting from
// the high bit down finds  ans = max{ t : T not in S_t }, and the answer is
// ans + 1 (or -1 when even one further ride misses T).  The answer is at
// most N-1 <= 99999 < 2^17, so 17 levels (2^0 .. 2^16) are enough.
//
// COMPLEXITY
// ----------
// L1, R1 : O((N + M) log M) with one sweep + heap pass per direction.
// Levels : 17 levels, each O(N log N) to build the sparse table and O(N) to
//          scan, i.e. O(N log^2 N) time and O(N log N) memory for the levels.
// Queries: 17 rounds, each rebuilding one sparse table pair, O(N log N) per
//          round plus O(1) per query, i.e. O(N log^2 N + Q log N).
// Memory : 17 * 2 * (N+1) ints for the levels plus two O(N log N) tables,
//          about 30 MB at N = 100000.

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>

using namespace std;

namespace fastin {
const int SZ = 1 << 22;
char buf[SZ];
int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
inline int rd() {
    int c = gc();
    while (c != -1 && c <= ' ')
        c = gc();
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}
}  // namespace fastin

static const int MAXN = 100005;
static const int MAXM = 200005;
static const int LOG = 17;    // 2^17 = 131072 > max answer 99999
static const int SLG = 18;    // sparse table levels

int N, K, M, Q;

int ra[MAXM], rb[MAXM];

int headR[MAXN], nxtR[MAXM];  // routes with A < B, bucketed by A
int headL[MAXN], nxtL[MAXM];  // routes with A > B, bucketed by window start

int L1a[MAXN], R1a[MAXN];

static int Lbuf[LOG][MAXN], Rbuf[LOG][MAXN];
int *Ls[LOG], *Rs[LOG];

static int spL[SLG][MAXN], spR[SLG][MAXN];
static int lg2v[MAXN];

static int qs[50005], qt[50005], ql[50005], qr[50005], ansv[50005];

void buildST(int (*st)[MAXN], const int *a, bool wantMax) {
    for (int i = 1; i <= N; i++) st[0][i] = a[i];
    for (int j = 1; (1 << j) <= N; j++) {
        int half = 1 << (j - 1), w = 1 << j;
        for (int i = 1; i + w - 1 <= N; i++) {
            st[j][i] = wantMax ? max(st[j - 1][i], st[j - 1][i + half])
                               : min(st[j - 1][i], st[j - 1][i + half]);
        }
    }
}

inline int qminRange(int l, int r) {
    int k = lg2v[r - l + 1];
    return min(spL[k][l], spL[k][r - (1 << k) + 1]);
}
inline int qmaxRange(int l, int r) {
    int k = lg2v[r - l + 1];
    return max(spR[k][l], spR[k][r - (1 << k) + 1]);
}

int main() {
    N = fastin::rd();
    K = fastin::rd();
    M = fastin::rd();

    for (int i = 1; i <= M; i++) {
        int a = fastin::rd(), b = fastin::rd();
        ra[i] = a;
        rb[i] = b;
        if (a < b) {
            nxtR[i] = headR[a];
            headR[a] = i;
        } else {
            int st = max(a - K + 1, b + 1);
            nxtL[i] = headL[st];
            headL[st] = i;
        }
    }

    Q = fastin::rd();
    for (int i = 0; i < Q; i++) {
        qs[i] = fastin::rd();
        qt[i] = fastin::rd();
    }

    // ---- one-ride right reach: sweep x, keep routes whose boarding window
    // [A, min(A+K-1, B-1)] still contains x, take the largest terminal.
    {
        priority_queue<pair<int, int> > pq;  // (B, window end)
        for (int x = 1; x <= N; x++) {
            for (int i = headR[x]; i; i = nxtR[i]) {
                int e = min(ra[i] + K - 1, rb[i] - 1);
                pq.push(make_pair(rb[i], e));
            }
            while (!pq.empty() && pq.top().second < x) pq.pop();
            R1a[x] = pq.empty() ? x : max(x, pq.top().first);
        }
    }

    // ---- one-ride left reach, mirrored: window [max(A-K+1, B+1), A].
    {
        priority_queue<pair<int, int>, vector<pair<int, int> >,
                       greater<pair<int, int> > >
            pq;
        for (int x = 1; x <= N; x++) {
            for (int i = headL[x]; i; i = nxtL[i]) pq.push(make_pair(rb[i], ra[i]));
            while (!pq.empty() && pq.top().second < x) pq.pop();
            L1a[x] = pq.empty() ? x : min(x, pq.top().first);
        }
    }

    lg2v[1] = 0;
    for (int i = 2; i <= N; i++) lg2v[i] = lg2v[i >> 1] + 1;

    for (int k = 0; k < LOG; k++) {
        Ls[k] = Lbuf[k];
        Rs[k] = Rbuf[k];
    }
    memcpy(Ls[0], L1a, sizeof(int) * (N + 1));
    memcpy(Rs[0], R1a, sizeof(int) * (N + 1));

    for (int k = 1; k < LOG; k++) {
        buildST(spL, Ls[k - 1], false);
        buildST(spR, Rs[k - 1], true);
        for (int x = 1; x <= N; x++) {
            int l = Ls[k - 1][x], r = Rs[k - 1][x];
            Ls[k][x] = qminRange(l, r);
            Rs[k][x] = qmaxRange(l, r);
        }
    }

    for (int i = 0; i < Q; i++) {
        ql[i] = qr[i] = qs[i];
        ansv[i] = 0;
    }

    for (int k = LOG - 1; k >= 0; k--) {
        buildST(spL, Ls[k], false);
        buildST(spR, Rs[k], true);
        int step = 1 << k;
        for (int i = 0; i < Q; i++) {
            int nl = qminRange(ql[i], qr[i]);
            int nr = qmaxRange(ql[i], qr[i]);
            int t = qt[i];
            if (!(nl <= t && t <= nr)) {
                ql[i] = nl;
                qr[i] = nr;
                ansv[i] += step;
            }
        }
    }

    buildST(spL, Ls[0], false);
    buildST(spR, Rs[0], true);
    {
        char *out = new char[(size_t)Q * 13 + 16];
        int o = 0;
        for (int i = 0; i < Q; i++) {
            int nl = qminRange(ql[i], qr[i]);
            int nr = qmaxRange(ql[i], qr[i]);
            int t = qt[i];
            int res;
            if (qs[i] == qt[i])
                res = 0;  // not needed by the constraints, kept for safety
            else if (t >= nl && t <= nr)
                res = ansv[i] + 1;
            else
                res = -1;
            if (res < 0) {
                out[o++] = '-';
                out[o++] = '1';
            } else if (res == 0) {
                out[o++] = '0';
            } else {
                char tmp[12];
                int c = 0;
                while (res) {
                    tmp[c++] = (char)('0' + res % 10);
                    res /= 10;
                }
                while (c) out[o++] = tmp[--c];
            }
            out[o++] = '\n';
        }
        fwrite(out, 1, o, stdout);
        delete[] out;
    }
    return 0;
}
