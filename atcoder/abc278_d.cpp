#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) {
        cin >> A[i];
    }

    int Q;
    cin >> Q;

    // base value assigned by the most recent type-1 query
    long long base = 0;
    // whether a type-1 query has occurred
    bool has_base = false;
    // map from index to the accumulated additions since the last type-1 query
    unordered_map<int, long long> add;

    for (int q = 0; q < Q; q++) {
        int t;
        cin >> t;
        if (t == 1) {
            long long x;
            cin >> x;
            base = x;
            has_base = true;
            add.clear();
        } else if (t == 2) {
            int i;
            long long x;
            cin >> i >> x;
            add[i] += x;
        } else {
            int i;
            cin >> i;
            long long val;
            if (has_base) {
                val = base;
                auto it = add.find(i);
                if (it != add.end()) {
                    val += it->second;
                }
            } else {
                val = A[i];
                auto it = add.find(i);
                if (it != add.end()) {
                    val += it->second;
                }
            }
            cout << val << '\n';
        }
    }

    return 0;
}
