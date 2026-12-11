#include <bits/stdc++.h>
using namespace std;

/* Segment tree over a power-of-two size; every node keeps
   - the sum of the three attributes over its interval,
   - a pending affine map (3x3 matrix M and vector b): v -> M*v + b. */

static const int MOD = 998244353;

int SZ;
vector<int> sm;      /* [3][nodes] flattened as sm[comp*nodes + node] */
vector<int> mt;      /* [9][nodes] */
vector<int> of;      /* [3][nodes] */
int NN;

static inline void mulMatVec(const int* M, const int* v, int* out) {
    for (int i = 0; i < 3; ++i) {
        long long s = 0;
        for (int j = 0; j < 3; ++j) s += (long long)M[i * 3 + j] * v[j];
        out[i] = (int)(s % MOD);
    }
}

/* apply map (M,b) to node nd covering len elements */
void applyNode(int nd, const int* M, const int* b, int len) {
    int sum[3], res[3];
    for (int i = 0; i < 3; ++i) sum[i] = sm[i * NN + nd];
    mulMatVec(M, sum, res);
    for (int i = 0; i < 3; ++i) {
        long long v = res[i] + (long long)b[i] * len;
        sm[i * NN + nd] = (int)(v % MOD);
    }
    int M0[9], b0[3], nm[9], nb[3];
    for (int i = 0; i < 9; ++i) M0[i] = mt[i * NN + nd];
    for (int i = 0; i < 3; ++i) b0[i] = of[i * NN + nd];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            long long acc = 0;
            for (int k = 0; k < 3; ++k) acc += (long long)M[i * 3 + k] * M0[k * 3 + j];
            nm[i * 3 + j] = (int)(acc % MOD);
        }
    for (int i = 0; i < 3; ++i) {
        long long acc = b[i];
        for (int k = 0; k < 3; ++k) acc += (long long)M[i * 3 + k] * b0[k];
        nb[i] = (int)(acc % MOD);
    }
    for (int i = 0; i < 9; ++i) mt[i * NN + nd] = nm[i];
    for (int i = 0; i < 3; ++i) of[i * NN + nd] = nb[i];
}

void pushDown(int nd, int l, int r) {
    if (l == r) return;
    int M[9], b[3];
    for (int i = 0; i < 9; ++i) M[i] = mt[i * NN + nd];
    for (int i = 0; i < 3; ++i) b[i] = of[i * NN + nd];
    bool idm = (M[0] == 1 && M[1] == 0 && M[2] == 0 && M[3] == 0 && M[4] == 1 && M[5] == 0 &&
                M[6] == 0 && M[7] == 0 && M[8] == 1);
    bool idb = (b[0] == 0 && b[1] == 0 && b[2] == 0);
    if (idm && idb) return;
    int mid = (l + r) >> 1;
    applyNode(nd * 2, M, b, mid - l + 1);
    applyNode(nd * 2 + 1, M, b, r - mid);
    for (int i = 0; i < 9; ++i) mt[i * NN + nd] = (i % 4 == 0) ? 1 : 0;
    for (int i = 0; i < 3; ++i) of[i * NN + nd] = 0;
}

void update(int nd, int l, int r, int ql, int qr, const int* M, const int* b) {
    if (ql <= l && r <= qr) { applyNode(nd, M, b, r - l + 1); return; }
    pushDown(nd, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(nd * 2, l, mid, ql, qr, M, b);
    if (qr > mid) update(nd * 2 + 1, mid + 1, r, ql, qr, M, b);
    for (int i = 0; i < 3; ++i)
        sm[i * NN + nd] = (int)(((long long)sm[i * NN + nd * 2] + sm[i * NN + nd * 2 + 1]) % MOD);
}

void query(int nd, int l, int r, int ql, int qr, int* out) {
    if (ql <= l && r <= qr) {
        for (int i = 0; i < 3; ++i) out[i] = (int)((out[i] + (long long)sm[i * NN + nd]) % MOD);
        return;
    }
    pushDown(nd, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) query(nd * 2, l, mid, ql, qr, out);
    if (qr > mid) query(nd * 2 + 1, mid + 1, r, ql, qr, out);
}

void build(int nd, int l, int r, const vector<array<int, 3> >& a) {
    for (int i = 0; i < 9; ++i) mt[i * NN + nd] = (i % 4 == 0) ? 1 : 0;
    of[0 * NN + nd] = of[1 * NN + nd] = of[2 * NN + nd] = 0;
    if (l == r) {
        for (int i = 0; i < 3; ++i) sm[i * NN + nd] = (l <= (int)a.size()) ? a[l - 1][i] : 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(nd * 2, l, mid, a);
    build(nd * 2 + 1, mid + 1, r, a);
    for (int i = 0; i < 3; ++i)
        sm[i * NN + nd] = (int)(((long long)sm[i * NN + nd * 2] + sm[i * NN + nd * 2 + 1]) % MOD);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<array<int, 3> > a(n);
    for (int i = 0; i < n; ++i) scanf("%d %d %d", &a[i][0], &a[i][1], &a[i][2]);
    SZ = 1;
    while (SZ < n) SZ <<= 1;
    NN = 2 * SZ;
    sm.assign(3 * NN, 0);
    mt.assign(9 * NN, 0);
    of.assign(3 * NN, 0);
    build(1, 1, SZ, a);

    int m;
    if (scanf("%d", &m) != 1) return 0;
    /* constant matrices for the seven operations */
    int M1[9] = {1, 1, 0, 0, 1, 0, 0, 0, 1};
    int M2[9] = {1, 0, 0, 0, 1, 1, 0, 0, 1};
    int M3[9] = {1, 0, 0, 0, 1, 0, 1, 0, 1};
    int Z3[3] = {0, 0, 0};
    for (int q = 0; q < m; ++q) {
        int opt, l, r;
        scanf("%d %d %d", &opt, &l, &r);
        if (opt == 7) {
            int out[3] = {0, 0, 0};
            query(1, 1, SZ, l, r, out);
            printf("%d %d %d\n", out[0], out[1], out[2]);
        } else if (opt == 1) {
            update(1, 1, SZ, l, r, M1, Z3);
        } else if (opt == 2) {
            update(1, 1, SZ, l, r, M2, Z3);
        } else if (opt == 3) {
            update(1, 1, SZ, l, r, M3, Z3);
        } else {
            long long v;
            scanf("%lld", &v);
            v %= MOD;
            if (opt == 4) {
                int M[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
                int b[3] = {(int)v, 0, 0};
                update(1, 1, SZ, l, r, M, b);
            } else if (opt == 5) {
                int M[9] = {1, 0, 0, 0, (int)v, 0, 0, 0, 1};
                update(1, 1, SZ, l, r, M, Z3);
            } else {
                int M[9] = {1, 0, 0, 0, 1, 0, 0, 0, 0};
                int b[3] = {0, 0, (int)v};
                update(1, 1, SZ, l, r, M, b);
            }
        }
    }
    return 0;
}
