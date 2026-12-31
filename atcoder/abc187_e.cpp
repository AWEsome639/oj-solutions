#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> A(N - 1), B(N - 1);
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        scanf("%d %d", &A[i], &B[i]);
        A[i]--; B[i]--;
        adj[A[i]].push_back(B[i]);
        adj[B[i]].push_back(A[i]);
    }
    vector<int> par(N, -1), tin(N, 0), tout(N, 0), order;
    order.reserve(N);
    vector<int> it(N, 0), st;
    st.push_back(0);
    par[0] = 0;
    tin[0] = 0;
    order.push_back(0);
    int timer = 1;
    while (!st.empty()) {
        int v = st.back();
        if (it[v] < (int)adj[v].size()) {
            int to = adj[v][it[v]++];
            if (to == par[v]) continue;
            par[to] = v;
            tin[to] = timer++;
            order.push_back(to);
            st.push_back(to);
        } else {
            tout[v] = timer;
            st.pop_back();
        }
    }
    vector<long long> diff(N + 1, 0);
    long long base = 0;
    int Q;
    scanf("%d", &Q);
    for (int qi = 0; qi < Q; qi++) {
        int t, e;
        long long x;
        scanf("%d %d %lld", &t, &e, &x);
        int a = A[e - 1], b = B[e - 1];
        bool bIsChildOfA = (par[b] == a);
        if (t == 1) {
            if (bIsChildOfA) {
                base += x;
                diff[tin[b]] -= x;
                diff[tout[b]] += x;
            } else {
                diff[tin[a]] += x;
                diff[tout[a]] -= x;
            }
        } else {
            if (bIsChildOfA) {
                diff[tin[b]] += x;
                diff[tout[b]] -= x;
            } else {
                base += x;
                diff[tin[a]] -= x;
                diff[tout[a]] += x;
            }
        }
    }
    vector<long long> val(N, 0);
    long long cur = 0;
    for (int p = 0; p < N; p++) { cur += diff[p]; val[p] = cur; }
    vector<long long> res(N, 0);
    for (int v = 0; v < N; v++) res[v] = base + val[tin[v]];
    for (int i = 0; i < N; i++) printf("%lld\n", res[i]);
    return 0;
}
