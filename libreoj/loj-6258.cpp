#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> s;
vector<queue<long long>> raw;
vector<int> cooked;
vector<int> bit;
set<int> active;

void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}
int sum(int i) {
    int r = 0;
    for (; i > 0; i -= i & -i) r += bit[i];
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        s.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> s[i];
        raw.assign(n + 1, queue<long long>());
        cooked.assign(n + 1, 0);
        bit.assign(n + 1, 0);
        active.clear();

        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<pair<long long, int>>> heap;

        int Q;
        cin >> Q;
        while (Q--) {
            long long t;
            int op;
            cin >> t >> op;
            while (!heap.empty() && heap.top().first <= t) {
                int id = heap.top().second;
                heap.pop();
                if (!raw[id].empty()) raw[id].pop();
                if (cooked[id] == 0) active.insert(id);
                cooked[id]++;
                add(id, 1);
            }
            if (op == 0) {
                int id;
                cin >> id;
                raw[id].push(t);
                heap.push(make_pair(t + s[id], id));
            } else if (op == 1) {
                if (active.empty()) {
                    cout << "Yazid is angry.\n";
                } else {
                    int id = *active.begin();
                    cooked[id]--;
                    add(id, -1);
                    if (cooked[id] == 0) active.erase(id);
                    cout << id << '\n';
                }
            } else if (op == 2) {
                int id;
                cin >> id;
                if (cooked[id] > 0) {
                    cooked[id]--;
                    add(id, -1);
                    if (cooked[id] == 0) active.erase(id);
                    cout << "Succeeded!\n";
                } else if (!raw[id].empty()) {
                    long long dl = raw[id].front() + s[id];
                    cout << dl - t << '\n';
                } else {
                    cout << "YJQQQAQ is angry.\n";
                }
            } else {
                int l, r;
                cin >> l >> r;
                cout << sum(r) - sum(l - 1) << '\n';
            }
        }
    }
    return 0;
}
// Time: O((n+Q) log n), Memory: O(n+Q)
