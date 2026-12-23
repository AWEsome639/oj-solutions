#include <bits/stdc++.h>
using namespace std;
struct Query { int type, a, b, c; };
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; ++i) scanf("%d", &A[i]);
    int Q;
    scanf("%d", &Q);
    vector<Query> qs(Q);
    for (int i = 0; i < Q; ++i) {
        int tp;
        scanf("%d", &tp);
        if (tp == 0) {
            int a, b, c;
            scanf("%d %d %d", &a, &b, &c);
            qs[i] = {0, a, b, c};
        } else {
            int a, b;
            scanf("%d %d", &a, &b);
            qs[i] = {1, a, b, 0};
        }
    }
    vector<vector<int>> vals(N + 1);
    for (int i = 1; i <= N; ++i) {
        for (int j = i; j <= N; j += j & -j) vals[j].push_back(A[i]);
    }
    for (const auto &q : qs) {
        if (q.type == 1) {
            for (int j = q.a; j <= N; j += j & -j) vals[j].push_back(q.b);
        }
    }
    vector<vector<int>> bit(N + 1);
    for (int i = 1; i <= N; ++i) {
        auto &v = vals[i];
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        bit[i].assign(v.size() + 1, 0);
    }
    auto add = [&](int pos, int val, int delta) {
        for (int i = pos; i <= N; i += i & -i) {
            int idx = (int)(lower_bound(vals[i].begin(), vals[i].end(), val) - vals[i].begin()) + 1;
            for (int k = idx; k < (int)bit[i].size(); k += k & -k) bit[i][k] += delta;
        }
    };
    auto countLess = [&](int pos, int threshold) {
        int res = 0;
        for (int i = pos; i > 0; i -= i & -i) {
            int idx = (int)(lower_bound(vals[i].begin(), vals[i].end(), threshold) - vals[i].begin());
            for (int k = idx; k > 0; k -= k & -k) res += bit[i][k];
        }
        return res;
    };
    vector<int> cur = A;
    for (int i = 1; i <= N; ++i) add(i, A[i], 1);
    string out;
    for (const auto &q : qs) {
        if (q.type == 0) {
            int a = q.a, b = q.b, c = q.c;
            int total = b - a + 1;
            int less = countLess(b, c) - countLess(a - 1, c);
            out += to_string(total - less);
            out.push_back('\n');
        } else {
            int pos = q.a, nv = q.b;
            if (cur[pos] != nv) {
                add(pos, cur[pos], -1);
                cur[pos] = nv;
                add(pos, nv, 1);
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
