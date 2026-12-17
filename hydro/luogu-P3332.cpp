#include <bits/stdc++.h>
using namespace std;

struct Operation {
    int type, l, r, id;
    long long c;
};

struct FenwickRange {
    int n;
    vector<long long> b1, b2;

    void init(int n_) {
        n = n_;
        b1.assign(n + 2, 0);
        b2.assign(n + 2, 0);
    }

    void add(vector<long long>& b, int i, long long v) {
        for (; i <= n; i += i & -i) b[i] += v;
    }

    void range_add(int l, int r, long long v) {
        if (l > r) return;
        add(b1, l, v);
        add(b1, r + 1, -v);
        add(b2, l, v * (long long)(l - 1));
        add(b2, r + 1, -v * (long long)r);
    }

    long long prefix_sum(int i) const {
        long long s1 = 0, s2 = 0;
        for (int x = i; x > 0; x -= x & -x) {
            s1 += b1[x];
            s2 += b2[x];
        }
        return s1 * (long long)i - s2;
    }

    long long range_sum(int l, int r) const {
        return prefix_sum(r) - prefix_sum(l - 1);
    }
};

vector<long long> values;
vector<long long> answer;
FenwickRange bit;

void solve(vector<Operation>& ops, int vl, int vr) {
    if (ops.empty()) return;

    if (vl == vr) {
        for (const auto& op : ops) {
            if (op.type == 2) answer[op.id] = values[vl];
        }
        return;
    }

    int mid = (vl + vr) >> 1;
    vector<Operation> left, right;
    left.reserve(ops.size());
    right.reserve(ops.size());

    for (const auto& original : ops) {
        Operation op = original;
        if (op.type == 1) {
            if (op.c > values[mid]) {
                bit.range_add(op.l, op.r, 1);
                right.push_back(op);
            } else {
                left.push_back(op);
            }
        } else {
            long long cnt = bit.range_sum(op.l, op.r);
            if (cnt >= op.c) {
                right.push_back(op);
            } else {
                op.c -= cnt;
                left.push_back(op);
            }
        }
    }

    for (const auto& op : right) {
        if (op.type == 1) bit.range_add(op.l, op.r, -1);
    }

    solve(left, vl, mid);
    solve(right, mid + 1, vr);
}

int main() {
    int n, m;
    if (scanf("%d%d", &n, &m) != 2) return 0;

    vector<Operation> ops;
    ops.reserve(m);
    values.reserve(m);

    int query_count = 0;
    for (int i = 0; i < m; ++i) {
        int type, l, r;
        long long c;
        scanf("%d%d%d%lld", &type, &l, &r, &c);
        if (type == 1) {
            values.push_back(c);
            ops.push_back({type, l, r, -1, c});
        } else {
            ops.push_back({type, l, r, query_count++, c});
        }
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    answer.assign(query_count, 0);
    bit.init(n);

    if (!values.empty()) {
        solve(ops, 0, (int)values.size() - 1);
    }

    for (int i = 0; i < query_count; ++i) {
        printf("%lld\n", answer[i]);
    }

    return 0;
}
