#include <vector>
#include <algorithm>
#include "sorting.h"

namespace {

int n_;
std::vector<int> *vis_;

int countCycles(const std::vector<int> &a) {
    int c = 0;
    std::vector<int> &vis = *vis_;
    for (int i = 0; i < n_; ++i) vis[i] = 0;
    for (int i = 0; i < n_; ++i)
        if (!vis[i]) {
            ++c;
            int j = i;
            while (!vis[j]) { vis[j] = 1; j = a[j]; }
        }
    return c;
}

}

int findSwapPairs(int N, int S[], int M, int X[], int Y[], int P[], int Q[]) {
    n_ = N;
    if (N <= 1) return 0;
    std::vector<int> S0(S, S + N);
    bool sorted = true;
    for (int i = 0; i < N; ++i) if (S[i] != i) { sorted = false; break; }
    if (sorted) return 0;

    std::vector<int> vis(N), tmp(N);
    vis_ = &vis;

    // d_r = N - (number of cycles of the array after applying Ermek's first r swaps to S)
    // g_r = d_r - r is non-increasing, so "d_r <= r" is monotone in r -> binary search.
    std::vector<int> cur(N);
    auto dAt = [&](int r) -> int {
        cur = S0;
        for (int i = 0; i < r; ++i) { int a = X[i], b = Y[i]; if (a != b) std::swap(cur[a], cur[b]); }
        return N - countCycles(cur);
    };

    int lo = 1, hi = M;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (dAt(mid) <= mid) hi = mid; else lo = mid + 1;
    }
    int R = lo;

    // ---- construction (backward-invariant, forward recursion) ----
    std::vector<int> A = S0, posA(N), posS(N);
    for (int i = 0; i < N; ++i) posS[S0[i]] = i;
    for (int i = 0; i < R; ++i) { int a = X[i], b = Y[i]; if (a != b) std::swap(A[a], A[b]); }
    for (int i = 0; i < N; ++i) posA[A[i]] = i;
    int d = N - countCycles(A);                     // d(W_0) = d_R <= R

    // eta = sigma^{-1}, sigma_0 = S^{-1} J_R^{-1};  J_R^{-1}(u) = posA[S[u]]
    std::vector<int> eta(N);
    for (int v = 0; v < N; ++v) eta[v] = posS[A[S0[v]]];
    for (int v = 0; v < N; ++v) posA[A[v]] = v;

    std::vector<int> stk;
    stk.reserve(N);
    for (int v = 0; v < N; ++v) if (eta[v] != v) stk.push_back(v);

    for (int i = 0; i < N; ++i) posA[S0[i]] = i;
    A = S0;

    for (int r = 0; r < R; ++r) {
        int rem = R - 1 - r;
        if (d <= rem) {
            P[r] = 0; Q[r] = 0;
        } else {
            int a = -1;
            while (!stk.empty()) { int u = stk.back(); stk.pop_back(); if (eta[u] != u) { a = u; break; } }
            int b = eta[a];
            std::swap(eta[a], eta[b]);
            if (eta[a] != a) stk.push_back(a);
            if (eta[b] != b) stk.push_back(b);
            --d;
            int ua = posA[S0[a]];                    // J_r^{-1}(a)
            int ub = posA[S0[b]];                    // J_r^{-1}(b)
            int xr = X[r], yr = Y[r];
            P[r] = (ua == xr) ? yr : ((ua == yr) ? xr : ua);
            Q[r] = (ub == xr) ? yr : ((ub == yr) ? xr : ub);
        }
        int a2 = X[r], b2 = Y[r];
        if (a2 != b2) { std::swap(A[a2], A[b2]); posA[A[a2]] = a2; posA[A[b2]] = b2; }
    }
    return R;
}
