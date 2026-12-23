#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<pair<int, int> > v(n);
        for (int i = 0; i < n; i++) {
            int l, w;
            scanf("%d %d", &l, &w);
            v[i] = make_pair(l, w);
        }
        // Sort by length ascending, then weight ascending (equal lengths can chain).
        sort(v.begin(), v.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
            if (a.first != b.first) return a.first < b.first;
            return a.second < b.second;
        });

        // Greedy: keep the ending weight of every opened chain.
        // For each stick, extend the chain with the largest ending weight
        // that is <= current weight; otherwise start a new chain.
        multiset<int> tails;
        for (int i = 0; i < n; i++) {
            int w = v[i].second;
            multiset<int>::iterator it = tails.upper_bound(w);
            if (it == tails.begin()) {
                tails.insert(w);          // no suitable chain, open a new one
            } else {
                --it;                     // best chain to extend
                tails.erase(it);
                tails.insert(w);
            }
        }
        printf("%d\n", (int)tails.size());
    }
    return 0;
}
