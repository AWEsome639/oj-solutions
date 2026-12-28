#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> depth(N + 1, 0);
    vector<int> tim(N + 1, 0);
    set<int> inserted;

    long long C = 0;

    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;

        if (inserted.empty()) {
            depth[x] = 0;
        } else {
            auto it = inserted.lower_bound(x);
            int pred = -1, succ = -1;

            if (it != inserted.begin()) {
                auto pit = it;
                --pit;
                pred = *pit;
            }
            if (it != inserted.end()) {
                succ = *it;
            }

            int parent;
            if (pred == -1) {
                parent = succ;
            } else if (succ == -1) {
                parent = pred;
            } else {
                parent = (tim[pred] > tim[succ]) ? pred : succ;
            }

            depth[x] = depth[parent] + 1;
        }

        C += depth[x];
        inserted.insert(x);
        tim[x] = i;

        cout << C << '\n';
    }

    return 0;
}
