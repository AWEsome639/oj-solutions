#include <bits/stdc++.h>
using namespace std;

int N, M, T, Q;
vector<int> ex, ey;

struct SegTree {
    int size;
    vector<array<int, 51>> f;
    SegTree(int n) {
        size = 1;
        while (size < n) size <<= 1;
        f.assign(size * 2, array<int, 51>());
        for (int i = 0; i < size * 2; i++)
            for (int s = 1; s <= N; s++) f[i][s] = s;
    }
    void build(const vector<int>& A) {
        for (int i = 0; i < T; i++) {
            int e = A[i];
            for (int s = 1; s <= N; s++)
                f[size + i][s] = (s == ex[e] ? ey[e] : s);
        }
        for (int i = size - 1; i >= 1; i--)
            for (int s = 1; s <= N; s++)
                f[i][s] = f[i << 1 | 1][f[i << 1][s]];
    }
    void update(int pos, int e) {
        int p = size + pos;
        for (int s = 1; s <= N; s++)
            f[p][s] = (s == ex[e] ? ey[e] : s);
        for (p >>= 1; p >= 1; p >>= 1)
            for (int s = 1; s <= N; s++)
                f[p][s] = f[p << 1 | 1][f[p << 1][s]];
    }
    // compose segment [l,r] 0-indexed; return mapping
    array<int, 51> query(int l, int r) {
        array<int, 51> L, R;
        for (int s = 1; s <= N; s++) { L[s] = s; R[s] = s; }
        l += size; r += size;
        while (l <= r) {
            if (l & 1) {
                array<int, 51> nxt;
                for (int s = 1; s <= N; s++) nxt[s] = f[l][L[s]];
                L = nxt;
                l++;
            }
            if (!(r & 1)) {
                array<int, 51> nxt;
                for (int s = 1; s <= N; s++) nxt[s] = R[f[r][s]];
                R = nxt;
                r--;
            }
            l >>= 1; r >>= 1;
        }
        array<int, 51> res;
        for (int s = 1; s <= N; s++) res[s] = R[L[s]];
        return res;
    }
};

int main() {
    scanf("%d %d", &N, &M);
    ex.resize(M + 1); ey.resize(M + 1);
    for (int i = 1; i <= M; i++) scanf("%d %d", &ex[i], &ey[i]);
    scanf("%d", &T);
    vector<int> A(T);
    for (int i = 0; i < T; i++) scanf("%d", &A[i]);
    SegTree seg(T);
    seg.build(A);
    scanf("%d", &Q);
    while (Q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int L, R, S;
            scanf("%d %d %d", &L, &R, &S);
            auto res = seg.query(L - 1, R - 1);
            printf("%d\n", res[S]);
        } else {
            int i, K;
            scanf("%d %d", &i, &K);
            seg.update(i - 1, K);
        }
    }
    return 0;
}
// Time: O((T+Q) N log T), Memory: O(T N)
