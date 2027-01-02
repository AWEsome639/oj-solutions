#include <bits/stdc++.h>
using namespace std;
struct Pt { int n; long long x; int coef; int qi; };
static bool cmpX(const Pt& a, const Pt& b) { return a.x < b.x; }
static bool cmpR(vector<int>* L, vector<int>* R, int a, int b) { return (*R)[a] < (*R)[b]; }
int main() {
    int N, M, Q;
    if (scanf("%d %d %d", &N, &M, &Q) != 3) return 1;
    vector<int> L(N), R(N);
    for (int i = 0; i < N; i++) scanf("%d %d", &L[i], &R[i]);
    vector<Pt> pts;
    pts.reserve((size_t)Q * 4);
    vector<int> LA(Q), LB(Q), LC(Q), LD(Q);
    for (int q = 0; q < Q; q++) {
        int A, B, C, D;
        scanf("%d %d %d %d", &A, &B, &C, &D);
        LA[q] = A; LB[q] = B; LC[q] = C; LD[q] = D;
        Pt p;
        p.n = B; p.x = D; p.coef = 1; p.qi = q; if (p.n > 0 && p.x > 0) pts.push_back(p);
        p.n = A - 1; p.x = D; p.coef = -1; p.qi = q; if (p.n > 0 && p.x > 0) pts.push_back(p);
        p.n = B; p.x = C - 1; p.coef = -1; p.qi = q; if (p.n > 0 && p.x > 0) pts.push_back(p);
        p.n = A - 1; p.x = C - 1; p.coef = 1; p.qi = q; if (p.n > 0 && p.x > 0) pts.push_back(p);
    }
    sort(pts.begin(), pts.end(), cmpX);
    size_t P = pts.size();
    vector<long long> Asum(P, 0), Csum(P, 0);
    vector<int> Acnt(P, 0), Ccnt(P, 0);
    // 第一遍：按 R_i <= x 加入，BIT 存 count 与 R 之和
    {
        vector<int> idx(N);
        for (int i = 0; i < N; i++) idx[i] = i;
        sort(idx.begin(), idx.end(), [&](int a, int b) { return R[a] < R[b]; });
        vector<long long> bitc(N + 1, 0), bits(N + 1, 0);
        size_t ptr = 0;
        for (size_t k = 0; k < P; k++) {
            long long x = pts[k].x;
            while (ptr < (size_t)N && R[idx[ptr]] <= x) {
                int pos = idx[ptr] + 1;
                for (int t = pos; t <= N; t += t & -t) { bitc[t] += 1; bits[t] += R[idx[ptr]]; }
                ptr++;
            }
            long long sc = 0, ss = 0;
            for (int t = pts[k].n; t > 0; t -= t & -t) { sc += bitc[t]; ss += bits[t]; }
            Acnt[k] = (int)sc;
            Asum[k] = ss;
        }
    }
    // 第二遍：按 L_i <= x 加入，BIT 存 count 与 L 之和
    {
        vector<int> idx(N);
        for (int i = 0; i < N; i++) idx[i] = i;
        sort(idx.begin(), idx.end(), [&](int a, int b) { return L[a] < L[b]; });
        vector<long long> bitc(N + 1, 0), bits(N + 1, 0);
        size_t ptr = 0;
        for (size_t k = 0; k < P; k++) {
            long long x = pts[k].x;
            while (ptr < (size_t)N && L[idx[ptr]] <= x) {
                int pos = idx[ptr] + 1;
                for (int t = pos; t <= N; t += t & -t) { bitc[t] += 1; bits[t] += L[idx[ptr]]; }
                ptr++;
            }
            long long sc = 0, ss = 0;
            for (int t = pts[k].n; t > 0; t -= t & -t) { sc += bitc[t]; ss += bits[t]; }
            Ccnt[k] = (int)sc;
            Csum[k] = ss;
        }
    }
    vector<long long> ans(Q, 0);
    for (size_t k = 0; k < P; k++) {
        long long x = pts[k].x;
        long long F = Asum[k] + x * ((long long)Ccnt[k] - (long long)Acnt[k])
                      + (long long)Ccnt[k] - Csum[k];
        ans[pts[k].qi] += (long long)pts[k].coef * F;
    }
    for (int q = 0; q < Q; q++) printf("%lld\n", ans[q]);
    return 0;
}
