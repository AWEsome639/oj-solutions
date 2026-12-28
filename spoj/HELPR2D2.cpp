#include <bits/stdc++.h>
using namespace std;

const int MAXS = 100000;

int seg[4 * MAXS];

void build(int node, int l, int r) {
    seg[node] = 0;
    if (l == r) return;
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
}

void update(int node, int l, int r, int idx, int val) {
    if (l == r) {
        seg[node] = val;
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid) update(node * 2, l, mid, idx, val);
    else update(node * 2 + 1, mid + 1, r, idx, val);
    seg[node] = max(seg[node * 2], seg[node * 2 + 1]);
}

int find_leftmost(int node, int l, int r, int need) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    if (seg[node * 2] >= need) return find_leftmost(node * 2, l, mid, need);
    else return find_leftmost(node * 2 + 1, mid + 1, r, need);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int K, n;
        cin >> K >> n;
        build(1, 0, MAXS - 1);

        int s = 0;
        long long totalVol = 0;

        for (int i = 0; i < n; ) {
            string token;
            cin >> token;
            if (token == "b") {
                int r, v;
                cin >> r >> v;
                for (int j = 0; j < r; ++j) {
                    totalVol += v;
                    if (seg[1] < v) {
                        update(1, 0, MAXS - 1, s, K - v);
                        s++;
                    } else {
                        int idx = find_leftmost(1, 0, MAXS - 1, v);
                        int cur = seg[1]; // not used, just placeholder
                        // need to get current rem at idx
                        // we can do a point query
                        int l = 0, r = MAXS - 1, node = 1;
                        int rem;
                        while (l < r) {
                            int mid = (l + r) / 2;
                            if (idx <= mid) {
                                node = node * 2;
                                r = mid;
                            } else {
                                node = node * 2 + 1;
                                l = mid + 1;
                            }
                        }
                        rem = seg[node];
                        update(1, 0, MAXS - 1, idx, rem - v);
                    }
                }
                i += r;
            } else {
                int v = stoi(token);
                totalVol += v;
                if (seg[1] < v) {
                    update(1, 0, MAXS - 1, s, K - v);
                    s++;
                } else {
                    int idx = find_leftmost(1, 0, MAXS - 1, v);
                    int l = 0, r = MAXS - 1, node = 1;
                    int rem;
                    while (l < r) {
                        int mid = (l + r) / 2;
                        if (idx <= mid) {
                            node = node * 2;
                            r = mid;
                        } else {
                            node = node * 2 + 1;
                            l = mid + 1;
                        }
                    }
                    rem = seg[node];
                    update(1, 0, MAXS - 1, idx, rem - v);
                }
                i++;
            }
        }

        long long w = (long long)s * K - totalVol;
        cout << s << " " << w << "\n";
    }

    return 0;
}
