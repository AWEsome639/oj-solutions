#include <bits/stdc++.h>
using namespace std;

struct Employee {
    int id;
    int salary;
    int height;
    int idx;
};

struct SegNode {
    int timestamp;
    int empIdx;
    SegNode() : timestamp(-1), empIdx(-1) {}
    SegNode(int t, int e) : timestamp(t), empIdx(e) {}
};

class SegTree {
    int n;
    vector<SegNode> tree;
public:
    SegTree(int size) {
        n = 1;
        while (n < size) n <<= 1;
        tree.assign(2 * n, SegNode());
    }
    void update(int pos, int timestamp, int empIdx) {
        pos += n;
        tree[pos] = SegNode(timestamp, empIdx);
        pos >>= 1;
        while (pos) {
            if (tree[pos << 1].timestamp >= tree[pos << 1 | 1].timestamp) {
                tree[pos] = tree[pos << 1];
            } else {
                tree[pos] = tree[pos << 1 | 1];
            }
            pos >>= 1;
        }
    }
    SegNode query(int l, int r) {
        l += n;
        r += n;
        SegNode res;
        while (l <= r) {
            if (l & 1) {
                if (tree[l].timestamp > res.timestamp) res = tree[l];
                l++;
            }
            if (!(r & 1)) {
                if (tree[r].timestamp > res.timestamp) res = tree[r];
                r--;
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int m, q;
        cin >> m >> q;
        vector<Employee> emp(m);
        vector<int> heights;
        heights.reserve(m);
        for (int i = 0; i < m; ++i) {
            cin >> emp[i].id >> emp[i].salary >> emp[i].height;
            emp[i].idx = i;
            heights.push_back(emp[i].height);
        }
        sort(heights.begin(), heights.end());
        heights.erase(unique(heights.begin(), heights.end()), heights.end());
        int H = (int)heights.size();

        vector<int> order(m);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return emp[a].salary > emp[b].salary;
        });

        vector<int> parent(m, -1);
        SegTree seg(H);

        for (int t = 0; t < m; ++t) {
            int idx = order[t];
            int hIdx = lower_bound(heights.begin(), heights.end(), emp[idx].height) - heights.begin();
            SegNode res = seg.query(hIdx, H - 1);
            if (res.timestamp != -1) {
                parent[idx] = res.empIdx;
            }
            seg.update(hIdx, t, idx);
        }

        vector<int> sub(m, 0);
        for (int i = m - 1; i >= 0; --i) {
            int idx = order[i];
            if (parent[idx] != -1) {
                sub[parent[idx]] += sub[idx] + 1;
            }
        }

        unordered_map<int, int> idToIdx;
        idToIdx.reserve(m * 2);
        for (int i = 0; i < m; ++i) {
            idToIdx[emp[i].id] = i;
        }

        while (q--) {
            int queryId;
            cin >> queryId;
            int idx = idToIdx[queryId];
            int bossId = (parent[idx] == -1) ? 0 : emp[parent[idx]].id;
            cout << bossId << " " << sub[idx] << "\n";
        }
    }
    return 0;
}
